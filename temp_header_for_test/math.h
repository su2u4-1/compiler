#ifndef _MATH_H
#define _MATH_H
#define HUGE_VALL (1.0L / 0.0L)
int isinf(long double x);
int isnan(long double x);
int signbit(long double x);
long double fabsl(long double x);
long double frexpl(long double x, int* exp);
long double ldexpl(long double x, int exp);
long double copysignl(long double x, long double y);
long double nanl(const char* tag);
#endif
