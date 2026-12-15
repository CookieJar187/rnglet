#include "rnglet.h"

#include <limits.h>

// Local utilities
static uint32_t state = 123456789;

static uint32_t get(void) {
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;

    return state;
}

// Control
void random_seed(const uint32_t seed)
{
    state = seed ? seed : 123456789;
}

// CLASSIC FAMILY
bool random_bool()
{
    return (get() >> 31) != 0;
}

#if INT_MAX <= INT16_MAX
    int random_int(const int min, const int max) {
        return random_int16_t(min, max);
    }
#elif INT_MAX <= INT32_MAX
    int random_int(const int min, const int max) {
        return random_int32_t(min, max);
    }
#elif INT_MAX <= INT64_MAX
    int random_int(const int min, const int max) {
        return random_int64_t(min, max);
    }
#else
    #error "SimpleRng does not support int wider than 64 bits."
#endif

float random_float(const float min, const float max)
{
    if (min > max)
        return 0;

    if (min == max)
        return min;

    float t = (get() >> 8) * (1.0f / 16777216.0f);

    return min + t * (max - min);
}

double random_double(const double min, const double max)
{
    if (min > max)
        return 0;

    if (min == max)
        return min;

    uint64_t value = ((uint64_t)get() << 21) | (get() >> 11);

    double t = value * (1.0 / 9007199254740992.0);

    return min + t * (max - min);
}

// UNSIGNED FAMILY
uint8_t random_uint8_t(const uint8_t min, const uint8_t max)
{
    if (min > max)
        return 0;

    if (min == max)
        return min;

    uint32_t range = (uint32_t)max - min + 1;
    uint32_t value = get();

    return min + (((uint64_t)value * range) >> 32);
}

uint16_t random_uint16_t(const uint16_t min, const uint16_t max)
{
    if (min > max)
        return 0;

    if (min == max)
        return min;

    uint32_t range = (uint32_t)max - min + 1;
    uint32_t value = get();

    return min + (((uint64_t)value * range) >> 32);
}

uint32_t random_uint32_t(const uint32_t min, const uint32_t max)
{
    if (min > max)
        return 0;

    if (min == max)
        return min;

    uint64_t range = (uint64_t)max - min + 1;
    uint32_t value = get();

    uint32_t random_number = ((uint64_t)value * range) >> 32;

    return random_number + min;
}

uint64_t random_uint64_t(const uint64_t min, const uint64_t max)
{
    if (min > max)
        return 0;

    if (min == max)
        return min;

    uint64_t range = max - min + 1;
    uint64_t value;

    if (range == 0) {
        value = ((uint64_t)get() << 32) | get();
        return value;
    }

    do {
        value = ((uint64_t)get() << 32) | get();
    } while (value < (uint64_t)(-range) % range);

    return min + value % range;
}

// SIGNED FAMILY
int8_t random_int8_t(const int8_t min, const int8_t max)
{
    if (min > max)
        return 0;

    if (min == max)
        return min;

    uint32_t range = (uint32_t)((int32_t)max - (int32_t)min + 1);
    uint32_t value = get();

    uint32_t offset = (uint32_t)(((uint64_t)value * range) >> 32);

    return (int8_t)((int32_t)min + (int32_t)offset);
}

int16_t random_int16_t(const int16_t min, const int16_t max)
{
    if (min > max)
        return 0;

    if (min == max)
        return min;

    uint32_t range = (uint32_t)((int32_t)max - (int32_t)min + 1);
    uint32_t value = get();

    uint32_t offset = (uint32_t)(((uint64_t)value * range) >> 32);

    return (int16_t)((int32_t)min + (int32_t)offset);
}

int32_t random_int32_t(const int32_t min, const int32_t max)
{
    if (min > max)
        return 0;

    if (min == max)
        return min;

    uint64_t range = (uint64_t)((int64_t)max - (int64_t)min + 1);
    uint32_t value = get();

    uint64_t offset = ((uint64_t)value * range) >> 32;

    return (int32_t)((int64_t)min + (int64_t)offset);
}

int64_t random_int64_t(const int64_t min, const int64_t max)
{
    if (min > max)
        return 0;

    if (min == max)
        return min;

    const uint64_t SIGN_BIT = UINT64_C(1) << 63;

    uint64_t low = (uint64_t)min ^ SIGN_BIT;
    uint64_t high = (uint64_t)max ^ SIGN_BIT;

    uint64_t range = high - low + 1;
    uint64_t value;

    if (range == 0) {
        value = ((uint64_t)get() << 32) | get();
    }
    else {
        do {
            value = ((uint64_t)get() << 32) | get();
        } while (value < (uint64_t)(-range) % range);

        value %= range;
    }

    uint64_t result = low + value;

    if (result < SIGN_BIT) {
        uint64_t magnitude = SIGN_BIT - result;

        if (magnitude == SIGN_BIT)
            return INT64_MIN;

        return -(int64_t)magnitude;
    }

    return (int64_t)(result - SIGN_BIT);
}

// GIMMICK FAMILY
static int8_t days_in_month(
    const int32_t year,
    const int8_t month
){
    switch (month)
    {
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
            return 31;

        case 4:
        case 6:
        case 9:
        case 11:
            return 30;

        case 2:
            if ((year % 4 == 0 && year % 100 != 0) ||
                (year % 400 == 0))
                return 29;

            return 28;

        default:
            return 0;
    }
}

rnglet_date random_date(const rnglet_date min, const rnglet_date max)
{
    int32_t year = random_int32_t(min.year, max.year);
    int8_t month;
    int8_t day;

    {
        int8_t upper_limit = 12;
        int8_t lower_limit = 1;

        if (year == min.year && year == max.year)
        {
            upper_limit = max.month;
            lower_limit = min.month;
        }
        else if (year == min.year)
        {
            lower_limit = min.month;
        }
        else if (year == max.year)
        {
            upper_limit = max.month;
        }

        month = random_int8_t(lower_limit, upper_limit);
    }

    {
        int8_t lower_limit = 1;
        int8_t upper_limit = days_in_month(year, month);

        if (year == min.year && month == min.month)
            lower_limit = min.day;

        if (year == max.year && month == max.month)
            upper_limit = max.day;

        day = random_int8_t(lower_limit, upper_limit);
    }
    
    rnglet_date output;
    output.day = day;
    output.month = month;
    output.year = year;

    return output;
}