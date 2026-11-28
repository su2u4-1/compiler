#ifndef TARGET_VALUE_H
#define TARGET_VALUE_H

// Supported only:
// - integer: 1..64 bits, 2's complement
// - float: IEEE 754 binary32 (32 bits), IEEE 754 binary64 (64 bits), x87 80-bit extended (80 bits, explicit integer bit), IEEE 754 binary128 (128 bits)

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    TV_OK,
    TV_OVERFLOW,
    TV_DIV_BY_ZERO,
    TV_SHIFT_NEGATIVE,
    TV_SHIFT_TOO_LARGE,
    TV_FLOAT_OUT_OF_RANGE,
    TV_FLOAT_UNDERFLOW,
    TV_INVALID_LITERAL,
    TV_LITERAL_SIZE_MISMATCH,
    TV_LITERAL_FORCED_UNSIGNED,
} TVStatus;

typedef enum {
    TV_LESS,
    TV_EQUAL,
    TV_GREATER,
    TV_UNORDERED,
} TVCompare;

typedef struct Float {
    uint64_t lo, hi;
    enum {
        FLOAT_KIND_32,
        FLOAT_KIND_64,
        FLOAT_KIND_80,
        FLOAT_KIND_128,
    } kind;
    enum {
        TV_FLOAT_NAN,
        TV_FLOAT_INF,
        TV_FLOAT_NORMAL,
    } flag;
    uint16_t exp;
    bool sign;
} Float;

typedef struct Integer {
    uint64_t value;
    uint8_t count_of_bits;  // 1..64
    bool is_unsigned;
} Integer;

Integer uintmax_to_integer(uintmax_t v, uint8_t count_of_bits, TVStatus* status);
Integer intmax_to_integer(intmax_t v, uint8_t count_of_bits, TVStatus* status);
uintmax_t integer_to_uintmax(Integer v, TVStatus* status);
intmax_t integer_to_intmax(Integer v, TVStatus* status);

Float long_double_to_float(long double v, uint8_t count_of_bits, TVStatus* status);
long double float_to_long_double(Float a, TVStatus* status);

Integer integer_add(Integer a, Integer b, TVStatus* status);
Integer integer_sub(Integer a, Integer b, TVStatus* status);
Integer integer_mul(Integer a, Integer b, TVStatus* status);
Integer integer_div(Integer a, Integer b, TVStatus* status);
Integer integer_mod(Integer a, Integer b, TVStatus* status);
Integer integer_neg(Integer a, TVStatus* status);
Integer integer_and(Integer a, Integer b);
Integer integer_or(Integer a, Integer b);
Integer integer_xor(Integer a, Integer b);
Integer integer_not(Integer a);
Integer integer_shl(Integer a, Integer b, TVStatus* status);
Integer integer_shr(Integer a, Integer b, TVStatus* status);

TVCompare integer_cmp(Integer a, Integer b);
bool integer_is_zero(Integer a);
Integer integer_cast(Integer a, uint8_t count_of_bits, bool is_unsigned);

Float float_addsub(Float a, Float b, bool subtract);
#define float_add(a, b) float_addsub(a, b, false)
#define float_sub(a, b) float_addsub(a, b, true)
Float float_mul(Float a, Float b);
Float float_div(Float a, Float b);
Float float_neg(Float a);

TVCompare float_cmp(Float a, Float b);
bool float_is_zero(Float a);
Float float_cast(Float a, uint8_t count_of_bits);

Float integer_to_float(Integer a, uint8_t count_of_bits);
Integer float_to_integer(Float a, uint8_t count_of_bits, bool is_unsigned, TVStatus* status);

Integer parse_literal_to_integer(const char* s, TVStatus* status);
Float parse_literal_to_float(const char* s, uint8_t count_of_bits, TVStatus* status);

#endif  // TARGET_VALUE_H
