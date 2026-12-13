# Rnglet

Rnglet (pronounced "arnglet") is a lightweight C library for pseudo-random number generation.

Inspired by `math.random()`, Lua's simple API.
- Call a function matching your desired type;
- Specify your desired range with `min` and `max` values;
- Receive a pseudo-random value within the range.

## Features

- **Lightweight:** Minimal implementation;
- **Fast:** Designed for frequent random number generation;
- **Straightforward API:** Separate functions for common C numeric types;
- **Cross-compiler compatibility:** Uses standard C integer operations, including for 64-bit range generation.

## Deterministic Randomness

Rnglet uses `Xorshift32`, a small and fast pseudo-random number generator.

This library prioritizes speed over perfectly uniform distribution. Some integer functions use faster range-reduction methods that can introduce slight bias toward certain values.

This library is intended for:
- High-frequency random number generation;
- Video game particle systems;
- Random NPC movement and behavior;
- Procedural generation;
- General-purpose application randomness.

Do **NOT** use Rnglet for cryptography, security-sensitive operations, or applications requiring cryptographically secure randomness.

**Xorshift32 is not cryptographically secure.**

## Currently Supported Types

```C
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
```

## Usage

Integer functions generate values within an inclusive range.

```C
int number = random_int(1, 10);
uint8_t particle_count = random_uint8_t(5, 20);
int32_t direction = random_int32_t(-100, 100);
```

Floating-point functions generate values within the specified bounds using normalized pseudo-random values and linear interpolation.

```C
float direction = random_float(-1.0f, 1.0f);
double position = random_double(0.0, 100.0);
```

If `min` is greater than `max`, the functions return zero. If both bounds are equal, the functions return that value.

## Portability Notes

Rnglet supports implementations where `int` fits within `int64_t`. Implementations with wider `int` types are not supported.

Although `random_int()` adapts to different int widths at compile time, its underlying generator remains `32-bit`.

For more consistent behavior across platforms, prefer explicitly sized types such as `random_int32_t()` and `random_uint32_t()`.