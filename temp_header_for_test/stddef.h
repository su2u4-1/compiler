#ifndef _STDDEF_H
#define _STDDEF_H
typedef unsigned long long size_t;
typedef long long ptrdiff_t;
typedef struct {
    long long a;
    long double b;
} max_align_t;
#define NULL ((void*)0)
#endif
