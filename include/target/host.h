#ifndef TARGET_HOST_H
#define TARGET_HOST_H

// the machine that compiles this compiler

#include <complex.h>
#include <stddef.h>

// 1: IEEE 754 binary64, 2: x87 80-bit extended, 3: IEEE 754 binary128
#define LONG_DOUBLE_MODE 2
// 64: IEEE 754 binary64, 80: x87 80-bit extended, 128: IEEE 754 binary128
#define LONG_DOUBLE_BITS 80

#define TARGET_FLOAT_MANT_DIG 24
#define TARGET_FLOAT_MAX_EXP 128
#define TARGET_DOUBLE_MANT_DIG 53
#define TARGET_DOUBLE_MAX_EXP 1024
#define TARGET_LONG_DOUBLE_MANT_DIG 64
#define TARGET_LONG_DOUBLE_MAX_EXP 16384

#define CHAR_IS_SIGNED ((char)-1 < 0)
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

#endif  // TARGET_HOST_H
