#pragma once

#include <stdint.h>
#include <stdbool.h>

// Control
void random_seed(const uint32_t seed);

// Classic family
bool random_bool();
int random_int(const int min, const int max);
float random_float(const float min, const float max);
double random_double(const double min, const double max);

// Unsigned family
uint8_t random_uint8_t(const uint8_t min, const uint8_t max);
uint16_t random_uint16_t(const uint16_t min, const uint16_t max);
uint32_t random_uint32_t(const uint32_t min, const uint32_t max);
uint64_t random_uint64_t(const uint64_t min, const uint64_t max);

// Signed family
int8_t random_int8_t(const int8_t min, const int8_t max);
int16_t random_int16_t(const int16_t min, const int16_t max);
int32_t random_int32_t(const int32_t min, const int32_t max);
int64_t random_int64_t(const int64_t min, const int64_t max);

// Gimmick family
typedef struct rnglet_date
{
    int32_t year;
    int8_t day;
    int8_t month;
} rnglet_date;

rnglet_date random_date(const rnglet_date min, const rnglet_date max);