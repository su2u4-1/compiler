#ifndef TARGET_H
#define TARGET_H

#include <complex.h>
#include <float.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Supported targets only:
// - integer: at most 64 bits, 2's complement
// - float & double: IEEE 754 binary32 (float) and binary64 (double)
// - long double: one of IEEE 754 binary64, x87 80-bit extended, IEEE 754 binary128

// 1: IEEE 754 binary64, 2: x87 80-bit extended, 3: IEEE 754 binary128
#define LONG_DOUBLE_MODE 2
// 64: IEEE 754 binary64, 80: x87 80-bit extended, 128: IEEE 754 binary128
#define LONG_DOUBLE_BITS 80

#define TARGET_FLT_MANT_DIG 24
#define TARGET_FLT_MAX_EXP 128
#define TARGET_DOUBLE_MANT_DIG 53
#define TARGET_DOUBLE_MAX_EXP 1024
#define TARGET_LONG_DOUBLE_MANT_DIG 64
#define TARGET_LONG_DOUBLE_MAX_EXP 16384

#define CHAR_IS_SIGNED ((char)-1 < 0)
#define normalize_char(c, count) ((count) == 1 ? (CHAR_IS_SIGNED ? (int)(signed char)(c) : (int)(unsigned char)(c)) : (int)(c))
#define TARGET_IS_BIG_ENDIAN 0

// TODO: this is a placeholder for target-specific definitions. In a real implementation, these would be determined based on the target architecture and platform.
#define DEFAULT_INCLUDE_PATHS {"TODO"}  // TODO
#define COUNT_OF_DEFAULT_INCLUDE_PATHS 1
#define DEFAULT_DEFINES {"TODO"}  // TODO
#define COUNT_OF_DEFAULT_DEFINES 1

#define VOID_SIZE 0
#define CHAR_SIZE sizeof(char)
#define SIGNED_CHAR_SIZE sizeof(signed char)
#define UNSIGNED_CHAR_SIZE sizeof(unsigned char)
#define SHORT_SIZE sizeof(short)
#define UNSIGNED_SHORT_SIZE sizeof(unsigned short)
#define INT_SIZE sizeof(int)
#define UNSIGNED_INT_SIZE sizeof(unsigned int)
#define LONG_SIZE sizeof(long)
#define UNSIGNED_LONG_SIZE sizeof(unsigned long)
#define LONG_LONG_SIZE sizeof(long long)
#define UNSIGNED_LONG_LONG_SIZE sizeof(unsigned long long)
#define FLOAT_SIZE sizeof(float)
#define DOUBLE_SIZE sizeof(double)
#define LONG_DOUBLE_SIZE sizeof(long double)
#define BOOL_SIZE sizeof(_Bool)
#define POINTER_SIZE sizeof(void*)
#define SIZE_T_SIZE sizeof(size_t)
#define PTRDIFF_SIZE sizeof(ptrdiff_t)
#define ENUM_SIZE sizeof(int)

#define VOID_ALIGN 0
#define CHAR_ALIGN _Alignof(char)
#define SIGNED_CHAR_ALIGN _Alignof(signed char)
#define UNSIGNED_CHAR_ALIGN _Alignof(unsigned char)
#define SHORT_ALIGN _Alignof(short)
#define UNSIGNED_SHORT_ALIGN _Alignof(unsigned short)
#define INT_ALIGN _Alignof(int)
#define UNSIGNED_INT_ALIGN _Alignof(unsigned int)
#define LONG_ALIGN _Alignof(long)
#define UNSIGNED_LONG_ALIGN _Alignof(unsigned long)
#define LONG_LONG_ALIGN _Alignof(long long)
#define UNSIGNED_LONG_LONG_ALIGN _Alignof(unsigned long long)
#define FLOAT_ALIGN _Alignof(float)
#define DOUBLE_ALIGN _Alignof(double)
#define LONG_DOUBLE_ALIGN _Alignof(long double)
#define BOOL_ALIGN _Alignof(_Bool)
#define POINTER_ALIGN _Alignof(void*)
#define ENUM_ALIGN _Alignof(int)

// unsigned max of an N-byte type
#define TARGET_UMAX_OF_SIZE(size) (~0ULL >> (sizeof(unsigned long long) * 8 - (size) * 8))

#define TARGET_UNSIGNED_CHAR_MAX TARGET_UMAX_OF_SIZE(UNSIGNED_CHAR_SIZE)
#define TARGET_UNSIGNED_SHORT_MAX TARGET_UMAX_OF_SIZE(UNSIGNED_SHORT_SIZE)
#define TARGET_UNSIGNED_INT_MAX TARGET_UMAX_OF_SIZE(UNSIGNED_INT_SIZE)
#define TARGET_UNSIGNED_LONG_MAX TARGET_UMAX_OF_SIZE(UNSIGNED_LONG_SIZE)
#define TARGET_UNSIGNED_LONG_LONG_MAX TARGET_UMAX_OF_SIZE(UNSIGNED_LONG_LONG_SIZE)

#define TARGET_SIGNED_CHAR_MAX (TARGET_UMAX_OF_SIZE(SIGNED_CHAR_SIZE) >> 1)
#define TARGET_SHORT_MAX (TARGET_UMAX_OF_SIZE(SHORT_SIZE) >> 1)
#define TARGET_INT_MAX (TARGET_UMAX_OF_SIZE(INT_SIZE) >> 1)
#define TARGET_LONG_MAX (TARGET_UMAX_OF_SIZE(LONG_SIZE) >> 1)
#define TARGET_LONG_LONG_MAX (TARGET_UMAX_OF_SIZE(LONG_LONG_SIZE) >> 1)
#define TARGET_CHAR_MAX (CHAR_IS_SIGNED ? TARGET_UMAX_OF_SIZE(CHAR_SIZE) >> 1 : TARGET_UMAX_OF_SIZE(CHAR_SIZE))

#define TARGET_UNSIGNED_CHAR_MIN 0
#define TARGET_UNSIGNED_SHORT_MIN 0
#define TARGET_UNSIGNED_INT_MIN 0
#define TARGET_UNSIGNED_LONG_MIN 0
#define TARGET_UNSIGNED_LONG_LONG_MIN 0

#define TARGET_SIGNED_CHAR_MIN (-(long long)(TARGET_UMAX_OF_SIZE(SIGNED_CHAR_SIZE) >> 1) - 1)
#define TARGET_SHORT_MIN (-(long long)(TARGET_UMAX_OF_SIZE(SHORT_SIZE) >> 1) - 1)
#define TARGET_INT_MIN (-(long long)(TARGET_UMAX_OF_SIZE(INT_SIZE) >> 1) - 1)
#define TARGET_LONG_MIN (-(long long)(TARGET_UMAX_OF_SIZE(LONG_SIZE) >> 1) - 1)
#define TARGET_LONG_LONG_MIN (-(long long)(TARGET_UMAX_OF_SIZE(LONG_LONG_SIZE) >> 1) - 1)
#define TARGET_CHAR_MIN (CHAR_IS_SIGNED ? -(long long)(TARGET_UMAX_OF_SIZE(CHAR_SIZE) >> 1) - 1 : 0)

#define TARGET_MAXINT_BITS (LONG_LONG_SIZE * 8)
#define TARGET_MAXINT_MAX TARGET_LONG_LONG_MAX
#define TARGET_MAXINT_MIN TARGET_LONG_LONG_MIN
#define TARGET_MAXUINT_MAX TARGET_UNSIGNED_LONG_LONG_MAX
#define TARGET_MAXUINT_MIN TARGET_UNSIGNED_LONG_LONG_MIN

#define TARGET_PTRDIFF_MAX (TARGET_UMAX_OF_SIZE(PTRDIFF_SIZE) >> 1)

#ifdef __STDC_NO_COMPLEX__
#define FLOAT_COMPLEX_SIZE (2 * sizeof(float))
#define DOUBLE_COMPLEX_SIZE (2 * sizeof(double))
#define LONG_DOUBLE_COMPLEX_SIZE (2 * sizeof(long double))
#define FLOAT_COMPLEX_ALIGN _Alignof(float)
#define DOUBLE_COMPLEX_ALIGN _Alignof(double)
#define LONG_DOUBLE_COMPLEX_ALIGN _Alignof(long double)
#else
#define FLOAT_COMPLEX_SIZE sizeof(float _Complex)
#define DOUBLE_COMPLEX_SIZE sizeof(double _Complex)
#define LONG_DOUBLE_COMPLEX_SIZE sizeof(long double _Complex)
#define FLOAT_COMPLEX_ALIGN _Alignof(float _Complex)
#define DOUBLE_COMPLEX_ALIGN _Alignof(double _Complex)
#define LONG_DOUBLE_COMPLEX_ALIGN _Alignof(long double _Complex)
#endif

#ifdef _Imaginary_I
#define FLOAT_IMAGINARY_SIZE sizeof(float _Imaginary)
#define DOUBLE_IMAGINARY_SIZE sizeof(double _Imaginary)
#define LONG_DOUBLE_IMAGINARY_SIZE sizeof(long double _Imaginary)
#define FLOAT_IMAGINARY_ALIGN _Alignof(float _Imaginary)
#define DOUBLE_IMAGINARY_ALIGN _Alignof(double _Imaginary)
#define LONG_DOUBLE_IMAGINARY_ALIGN _Alignof(long double _Imaginary)
#else
#define FLOAT_IMAGINARY_SIZE sizeof(float)
#define DOUBLE_IMAGINARY_SIZE sizeof(double)
#define LONG_DOUBLE_IMAGINARY_SIZE sizeof(long double)
#define FLOAT_IMAGINARY_ALIGN _Alignof(float)
#define DOUBLE_IMAGINARY_ALIGN _Alignof(double)
#define LONG_DOUBLE_IMAGINARY_ALIGN _Alignof(long double)
#endif

// Supported only:
// - integer: 1..64 bits, 2's complement
// - float: IEEE 754 binary32 (32 bits), IEEE 754 binary64 (64 bits), x87 80-bit extended (80 bits, explicit integer bit), IEEE 754 binary128 (128 bits)

int hex_digit_value(char c);

typedef enum {
    TV_OK,
    TV_OVERFLOW,
    TV_DIV_BY_ZERO,
    TV_SHIFT_NEGATIVE,
    TV_SHIFT_TOO_LARGE,
    TV_FLOAT_OUT_OF_RANGE,
    TV_FLOAT_UNDERFLOW,
    TV_INVALID_LITERAL,
    TV_LITERAL_FORCED_UNSIGNED,
} TVStatus;

typedef enum {
    TV_LESS,
    TV_EQUAL,
    TV_GREATER,
    TV_UNORDERED,
} TVCompare;

typedef enum FloatSourceType {
    SOURCE_TYPE_FLOAT,
    SOURCE_TYPE_DOUBLE,
    SOURCE_TYPE_LONG_DOUBLE,
} FloatSourceType;

typedef enum IntegerSourceType {
    SOURCE_TYPE_CHAR,
    SOURCE_TYPE_SIGNED_CHAR,
    SOURCE_TYPE_UNSIGNED_CHAR,
    SOURCE_TYPE_SHORT,
    SOURCE_TYPE_UNSIGNED_SHORT,
    SOURCE_TYPE_INT,
    SOURCE_TYPE_UNSIGNED_INT,
    SOURCE_TYPE_LONG,
    SOURCE_TYPE_UNSIGNED_LONG,
    SOURCE_TYPE_LONG_LONG,
    SOURCE_TYPE_UNSIGNED_LONG_LONG,
} IntegerSourceType;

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
    FloatSourceType source_type;
    uint16_t exp;
    bool sign;
} Float;

typedef struct Integer {
    uint64_t value;
    uint8_t count_of_bits;  // 1..64
    IntegerSourceType source_type;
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
Float parse_literal_to_float(const char* s, TVStatus* status);

typedef enum StringCharEscapeResult {
    ESC_OK,
    ESC_UNKNOWN,             // \q             warning
    ESC_NON_STANDARD,        // \e \( \{ \[ \% warning
    ESC_NO_HEX_DIGITS,       // \x             error
    ESC_HEX_OUT_OF_RANGE,    // \x100          warning
    ESC_OCT_OUT_OF_RANGE,    // \777           warning
    ESC_UCN_INCOMPLETE,      // \u12           error
    ESC_UCN_INVALID,         // \u0041 \ud800  error
    ESC_UCN_UNSUPPORTED,     // UCN in ASCII   warning
    LITERAL_NOT_TERMINATED,  // "abc           error
    CHAR_EMPTY,              // ''             error
    CHAR_MULTI,              // 'ab'           warning
    CHAR_TOO_LONG,           // 'abcde'        warning
} StringCharEscapeResult;

typedef struct StringLiteral {
    const char* data;
    size_t length;
} StringLiteral;

#define is_invalid_ucn(v) (((v) < 0xA0 && (v) != 0x24 && (v) != 0x40 && (v) != 0x60) || ((v) >= 0xD800 && (v) <= 0xDFFF) || (v) > 0x10FFFF)
#define is_error_escape(e) ((e) == ESC_NO_HEX_DIGITS || (e) == ESC_UCN_INCOMPLETE || (e) == ESC_UCN_INVALID || (e) == LITERAL_NOT_TERMINATED || (e) == CHAR_EMPTY)

typedef enum Charset {
    CHARSET_ASCII,
    CHARSET_UTF8,
    CHARSET_UTF16,
    CHARSET_UTF32,
} Charset;
#define TARGET_EXEC_CHARSET CHARSET_UTF8

typedef struct CharLiteral {
    uint32_t value;
    bool is_raw;
} CharLiteral;

CharLiteral read_source_char(const char* s, size_t* pos, StringCharEscapeResult* result);
size_t encode_literal_char(CharLiteral c, unsigned char out[4]);
int decode_char_literal(const char* s, bool* has_error, void report_error(StringCharEscapeResult result, size_t pos, void* ctx), void* ctx);
StringLiteral decode_string_literal(const char* s, void report_error(StringCharEscapeResult result, size_t pos, void* ctx), void* ctx);
const char* escape_message(StringCharEscapeResult result);

#endif  // TARGET_H
