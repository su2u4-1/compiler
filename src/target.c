#include "target.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lib.h"

// Supported only:
// - integer: 1..64 bits, 2's complement
// - float: IEEE 754 binary32 (32 bits), IEEE 754 binary64 (64 bits), x87 80-bit extended (80 bits, explicit integer bit), IEEE 754 binary128 (128 bits)

int hex_digit_value(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

#define check_int(a) assert((a).count_of_bits >= 1 && (a).count_of_bits <= 64)
#define check_float(a) assert(float_is_valid(a))
#define check_int_ab assert(a.count_of_bits >= 1 && a.count_of_bits <= 64 && a.count_of_bits == b.count_of_bits && a.is_unsigned == b.is_unsigned)

#define is_negative(a) (!a.is_unsigned && ((a.value >> 63) & 1) != 0)
#define as_int64(v) (v <= (uint64_t)INT64_MAX ? (int64_t)v : -(int64_t)~v - 1)
#define with_value(v) normalize_integer((Integer){.value = v, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, NULL)

#define u128_is_zero(a) (a.hi == 0 && a.lo == 0)
#define check_float_ab \
    check_float(a);    \
    check_float(b);    \
    assert(a.kind == b.kind)

static const uint64_t one_u64 = 1;

static IntegerSourceType default_source_type(uint8_t count_of_bits, bool is_unsigned) {
    if (count_of_bits <= CHAR_SIZE * 8)
        return is_unsigned ? SOURCE_TYPE_UNSIGNED_CHAR : SOURCE_TYPE_SIGNED_CHAR;
    if (count_of_bits <= SHORT_SIZE * 8)
        return is_unsigned ? SOURCE_TYPE_UNSIGNED_SHORT : SOURCE_TYPE_SHORT;
    if (count_of_bits <= INT_SIZE * 8)
        return is_unsigned ? SOURCE_TYPE_UNSIGNED_INT : SOURCE_TYPE_INT;
    if (count_of_bits <= LONG_SIZE * 8)
        return is_unsigned ? SOURCE_TYPE_UNSIGNED_LONG : SOURCE_TYPE_LONG;
    return is_unsigned ? SOURCE_TYPE_UNSIGNED_LONG_LONG : SOURCE_TYPE_LONG_LONG;
}

static Integer normalize_integer(Integer a, bool* changed) {
    check_int(a);
    uint64_t old = a.value;
    uint64_t mask = a.count_of_bits == 64 ? UINT64_MAX : (one_u64 << a.count_of_bits) - 1;
    uint64_t sign = one_u64 << (a.count_of_bits - 1);
    a.value &= mask;
    if (!a.is_unsigned && (a.value & sign) != 0)
        a.value |= ~mask;
    if (changed != NULL)
        *changed = a.value != old;
    return a;
}

Integer uintmax_to_integer(uintmax_t v, uint8_t count_of_bits, TVStatus* status) {
    assert(count_of_bits >= 1 && count_of_bits <= 64);
    if (v > UINT64_MAX) {
        if (status) *status = TV_OVERFLOW;
        return (Integer){.value = 0, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, true), .is_unsigned = true};
    }
    bool changed = false;
    Integer r = normalize_integer((Integer){.value = v, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, true), .is_unsigned = true}, &changed);
    if (status) *status = changed ? TV_OVERFLOW : TV_OK;
    return r;
}
Integer intmax_to_integer(intmax_t v, uint8_t count_of_bits, TVStatus* status) {
    assert(count_of_bits >= 1 && count_of_bits <= 64);
    if (v < INT64_MIN || v > INT64_MAX) {
        if (status) *status = TV_OVERFLOW;
        return (Integer){.value = 0, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, false), .is_unsigned = false};
    }
    bool changed = false;
    Integer r = normalize_integer((Integer){.value = (uint64_t)v, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, false), .is_unsigned = false}, &changed);
    if (status) *status = changed ? TV_OVERFLOW : TV_OK;
    return r;
}
uintmax_t integer_to_uintmax(Integer v, TVStatus* status) {
    check_int(v);
    if (status) *status = TV_OK;
    if (!v.is_unsigned && v.value > (uint64_t)INT64_MAX) {
        if (status) *status = TV_OVERFLOW;
        return 0;
    }
    return (uintmax_t)v.value;
}
intmax_t integer_to_intmax(Integer v, TVStatus* status) {
    check_int(v);
    if (status) *status = TV_OK;
    if (v.is_unsigned && v.value > (uint64_t)INT64_MAX) {
        if (status) *status = TV_OVERFLOW;
        return 0;
    }
    return as_int64(v.value);
}

Integer integer_add(Integer a, Integer b, TVStatus* status) {
    check_int_ab;
    bool changed = false;
    Integer r = normalize_integer((Integer){.value = a.value + b.value, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, &changed);
    bool overflow = a.count_of_bits < 64 ? changed : is_negative(a) == is_negative(b) && is_negative(r) != is_negative(a);
    if (status) *status = (!a.is_unsigned && overflow) ? TV_OVERFLOW : TV_OK;
    return r;
}
Integer integer_sub(Integer a, Integer b, TVStatus* status) {
    check_int_ab;
    bool changed = false;
    Integer r = normalize_integer((Integer){.value = a.value - b.value, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, &changed);
    bool overflow = a.count_of_bits < 64 ? changed : is_negative(a) != is_negative(b) && is_negative(r) != is_negative(a);
    if (status) *status = (!a.is_unsigned && overflow) ? TV_OVERFLOW : TV_OK;
    return r;
}
Integer integer_mul(Integer a, Integer b, TVStatus* status) {
    check_int_ab;
    Integer r = with_value(a.value * b.value);
    bool overflow = false;
    if (!a.is_unsigned) {
        uint64_t ma = is_negative(a) ? 0 - a.value : a.value;
        uint64_t mb = is_negative(b) ? 0 - b.value : b.value;
        bool neg = is_negative(a) != is_negative(b);
        uint64_t limit = (one_u64 << (a.count_of_bits - 1)) - (neg ? 0 : 1);
        overflow = ma != 0 && mb > limit / ma;
    }
    if (status) *status = overflow ? TV_OVERFLOW : TV_OK;
    return r;
}
Integer integer_div(Integer a, Integer b, TVStatus* status) {
    check_int_ab;
    if (b.value == 0) {
        if (status) *status = TV_DIV_BY_ZERO;
        return with_value(0);
    }
    if (status) *status = TV_OK;
    if (a.is_unsigned) return with_value(a.value / b.value);
    if (a.value == ((uint64_t)-1 << (a.count_of_bits - 1)) && as_int64(b.value) == -1) {
        if (status) *status = TV_OVERFLOW;
        return a;
    }
    return with_value((uint64_t)(as_int64(a.value) / as_int64(b.value)));
}
Integer integer_mod(Integer a, Integer b, TVStatus* status) {
    check_int_ab;
    if (b.value == 0) {
        if (status) *status = TV_DIV_BY_ZERO;
        return with_value(0);
    }
    if (status) *status = TV_OK;
    if (a.is_unsigned) return with_value(a.value % b.value);
    if (a.value == ((uint64_t)-1 << (a.count_of_bits - 1)) && as_int64(b.value) == -1) {
        if (status) *status = TV_OVERFLOW;
        return with_value(0);
    }
    return with_value((uint64_t)(as_int64(a.value) % as_int64(b.value)));
}
Integer integer_neg(Integer a, TVStatus* status) {
    check_int(a);
    if (status) *status = !a.is_unsigned && a.value == ((uint64_t)-1 << (a.count_of_bits - 1)) ? TV_OVERFLOW : TV_OK;
    return with_value(0 - a.value);
}
Integer integer_and(Integer a, Integer b) {
    check_int_ab;
    return with_value(a.value & b.value);
}
Integer integer_or(Integer a, Integer b) {
    check_int_ab;
    return with_value(a.value | b.value);
}
Integer integer_xor(Integer a, Integer b) {
    check_int_ab;
    return with_value(a.value ^ b.value);
}
Integer integer_not(Integer a) {
    check_int(a);
    return with_value(~a.value);
}
Integer integer_shl(Integer a, Integer b, TVStatus* status) {
    check_int(a);
    check_int(b);
    if (is_negative(b) || b.value >= a.count_of_bits) {
        if (status) *status = is_negative(b) ? TV_SHIFT_NEGATIVE : TV_SHIFT_TOO_LARGE;
        return with_value(0);
    }
    unsigned n = (unsigned)b.value;
    uint64_t signed_max = (one_u64 << (a.count_of_bits - 1)) - 1;
    bool overflow = !a.is_unsigned && (is_negative(a) || a.value > (signed_max >> n));
    if (status) *status = overflow ? TV_OVERFLOW : TV_OK;
    return with_value(a.value << n);
}
Integer integer_shr(Integer a, Integer b, TVStatus* status) {
    check_int(a);
    check_int(b);
    if (is_negative(b) || b.value >= a.count_of_bits) {
        if (status) *status = is_negative(b) ? TV_SHIFT_NEGATIVE : TV_SHIFT_TOO_LARGE;
        if (!is_negative(b) && is_negative(a))
            return with_value(UINT64_MAX);
        return with_value(0);
    }
    unsigned n = (unsigned)b.value;
    if (status) *status = TV_OK;
    if (is_negative(a))
        return with_value(~(~a.value >> n));
    return with_value(a.value >> n);
}

TVCompare integer_cmp(Integer a, Integer b) {
    check_int_ab;
    if (a.value == b.value) return TV_EQUAL;
    if (a.is_unsigned) return a.value < b.value ? TV_LESS : TV_GREATER;
    return as_int64(a.value) < as_int64(b.value) ? TV_LESS : TV_GREATER;
}
bool integer_is_zero(Integer a) {
    check_int(a);
    return a.value == 0;
}
Integer integer_cast(Integer a, uint8_t count_of_bits, bool is_unsigned) {
    check_int(a);
    return normalize_integer((Integer){.value = a.value, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, is_unsigned), .is_unsigned = is_unsigned}, NULL);
}

static const int float_exp_bits[] = {
    [FLOAT_KIND_32] = 8,
    [FLOAT_KIND_64] = 11,
    [FLOAT_KIND_80] = 15,
    [FLOAT_KIND_128] = 15,
};
static const int float_precision[] = {
    [FLOAT_KIND_32] = 24,
    [FLOAT_KIND_64] = 53,
    [FLOAT_KIND_80] = 64,
    [FLOAT_KIND_128] = 113,
};
static const int float_bias[] = {
    [FLOAT_KIND_32] = 127,
    [FLOAT_KIND_64] = 1023,
    [FLOAT_KIND_80] = 16383,
    [FLOAT_KIND_128] = 16383,
};
typedef struct {
    uint64_t hi, lo;
} U128;
static inline bool float_is_valid(Float a) {
    if (a.kind > FLOAT_KIND_128) return false;
    if (a.flag != TV_FLOAT_NORMAL) return a.flag == TV_FLOAT_NAN || a.flag == TV_FLOAT_INF;
    int p = float_precision[a.kind];
    if (a.exp >= (1u << float_exp_bits[a.kind]) - 1) return false;
    bool fits = p >= 64 ? (a.hi >> (p - 64)) == 0 : a.hi == 0 && (a.lo >> p) == 0;
    bool int_bit = p - 1 >= 64 ? ((a.hi >> (p - 1 - 64)) & 1) != 0 : ((a.lo >> (p - 1)) & 1) != 0;
    return fits && int_bit == (a.exp != 0);
}
static Float float_format(uint8_t count_of_bits) {
    Float r = {.lo = 0, .hi = 0, .flag = TV_FLOAT_NORMAL, .exp = 0, .sign = false};
    switch (count_of_bits) {
        case 32: r.kind = FLOAT_KIND_32; break;
        case 64: r.kind = FLOAT_KIND_64; break;
        case 80: r.kind = FLOAT_KIND_80; break;
        case 128: r.kind = FLOAT_KIND_128; break;
        default: assert(false); break;
    }
    if (count_of_bits == FLOAT_SIZE * 8)
        r.source_type = SOURCE_TYPE_FLOAT;
    else if (count_of_bits == DOUBLE_SIZE * 8)
        r.source_type = SOURCE_TYPE_DOUBLE;
    else
        r.source_type = SOURCE_TYPE_LONG_DOUBLE;
    return r;
}
static int u128_len(U128 a) {
    int n = 0;
    for (uint64_t t = a.hi != 0 ? a.hi : a.lo; t != 0; t >>= 1) n++;
    return a.hi != 0 ? n + 64 : n;
}
static U128 u128_shl(U128 a, int n) {
    if (n == 0) return a;
    if (n >= 64) return (U128){.hi = a.lo << (n - 64), .lo = 0};
    return (U128){.hi = (a.hi << n) | (a.lo >> (64 - n)), .lo = a.lo << n};
}
static U128 u128_shr(U128 a, int n) {
    if (n >= 128) return (U128){.hi = 0, .lo = 0};
    if (n == 0) return a;
    if (n >= 64) return (U128){.hi = 0, .lo = a.hi >> (n - 64)};
    return (U128){.hi = a.hi >> n, .lo = (a.lo >> n) | (a.hi << (64 - n))};
}
static bool u128_low_nonzero(U128 a, int n) {
    if (n <= 0) return false;
    if (n >= 128) return !u128_is_zero(a);
    if (n >= 64) return a.lo != 0 || (a.hi & (((one_u64) << (n - 64)) - 1)) != 0;
    return (a.lo & (((one_u64) << n) - 1)) != 0;
}
static U128 u128_add(U128 a, U128 b) {
    uint64_t lo = a.lo + b.lo;
    return (U128){.hi = a.hi + b.hi + (uint64_t)(lo < a.lo), .lo = lo};
}
static U128 u128_sub(U128 a, U128 b) {
    return (U128){.hi = a.hi - b.hi - (uint64_t)(a.lo < b.lo), .lo = a.lo - b.lo};
}
static int u128_cmp(U128 a, U128 b) {
    if (a.hi != b.hi) return a.hi < b.hi ? -1 : 1;
    if (a.lo != b.lo) return a.lo < b.lo ? -1 : 1;
    return 0;
}
static U128 u64_mul(uint64_t a, uint64_t b) {
    uint64_t a0 = a & UINT32_MAX, a1 = a >> 32, b0 = b & UINT32_MAX, b1 = b >> 32;
    uint64_t p00 = a0 * b0, p01 = a0 * b1, p10 = a1 * b0, p11 = a1 * b1;
    uint64_t mid = (p00 >> 32) + (p01 & UINT32_MAX) + (p10 & UINT32_MAX);
    return (U128){.hi = p11 + (p01 >> 32) + (p10 >> 32) + (mid >> 32), .lo = (mid << 32) | (p00 & UINT32_MAX)};
}
static U128 float_mant(Float a, int* e) {
    *e = (a.exp == 0 ? 1 : (int)a.exp) - float_bias[a.kind] - (float_precision[a.kind] - 1);
    return (U128){.hi = a.hi, .lo = a.lo};
}
static Float float_special(Float fmt, unsigned flag, bool sign) {
    fmt.lo = fmt.hi = 0;
    fmt.exp = 0;
    fmt.flag = flag;
    fmt.sign = sign;
    return fmt;
}

static Float float_pack(Float fmt, bool sign, U128 mant, int exp, bool sticky, TVStatus* status) {
    int p = float_precision[fmt.kind];
    int bias = float_bias[fmt.kind];
    int exp_max = (1 << float_exp_bits[fmt.kind]) - 1;
    Float r = float_special(fmt, TV_FLOAT_NORMAL, sign);
    if (status) *status = TV_OK;
    if (u128_is_zero(mant)) return r;
    int lead = exp + u128_len(mant) - 1;
    int q_min = (1 - bias) - (p - 1);
    int q = lead - (p - 1);
    if (q < q_min) q = q_min;
    U128 m;
    if (q > exp) {
        int shift = q - exp;
        m = u128_shr(mant, shift);
        bool round = (u128_shr(mant, shift - 1).lo & 1) != 0;
        bool rest = sticky || u128_low_nonzero(mant, shift - 1);
        if (round && (rest || (m.lo & 1) != 0)) m = u128_add(m, (U128){.hi = 0, .lo = 1});
        if (u128_is_zero(m)) {
            if (status) *status = TV_FLOAT_UNDERFLOW;
            return r;
        }
        if (u128_len(m) > p) {
            m = u128_shr(m, 1);
            q++;
        }
    } else {
        assert(!sticky);
        m = u128_shl(mant, exp - q);
    }
    lead = q + u128_len(m) - 1;
    if (lead - q == p - 1) {
        if (lead + bias >= exp_max) {
            if (status) *status = TV_FLOAT_OUT_OF_RANGE;
            r.flag = TV_FLOAT_INF;
            return r;
        }
        r.exp = (uint16_t)(lead + bias);
    }
    r.hi = m.hi;
    r.lo = m.lo;
    check_float(r);
    return r;
}
Float long_double_to_float(long double v, uint8_t count_of_bits, TVStatus* status) {
    Float fmt = float_format(count_of_bits);
    bool sign = signbit(v) != 0;
    if (isnan(v) || isinf(v)) {
        if (status) *status = TV_OK;
        return float_special(fmt, isnan(v) ? TV_FLOAT_NAN : TV_FLOAT_INF, sign);
    }
    int e = 0;
    long double m = ldexpl(frexpl(fabsl(v), &e), 64);
    uint64_t hi = (uint64_t)m;
    m = ldexpl(m - (long double)hi, 64);
    uint64_t lo = (uint64_t)m;
    bool sticky = m > (long double)lo;
    return float_pack(fmt, sign, (U128){.hi = hi, .lo = lo}, e - 128, sticky, status);
}
long double float_to_long_double(Float a, TVStatus* status) {
    check_float(a);
    if (status) *status = TV_OK;
    if (a.flag == TV_FLOAT_NAN) return copysignl(nanl(""), a.sign ? -1.0L : 1.0L);
    Float f = float_cast(a, LDBL_MANT_DIG <= 53 ? 64 : (LDBL_MANT_DIG <= 64 ? 80 : 128));
    if (f.flag == TV_FLOAT_INF) {
        if (status && a.flag != TV_FLOAT_INF) *status = TV_FLOAT_OUT_OF_RANGE;
        return a.sign ? -HUGE_VALL : HUGE_VALL;
    }
    if (status && float_is_zero(f) && !float_is_zero(a)) *status = TV_FLOAT_UNDERFLOW;
    int e;
    U128 m = float_mant(f, &e);
    long double r = ldexpl((long double)m.hi, e + 64) + ldexpl((long double)m.lo, e);
    return a.sign ? -r : r;
}

Float float_addsub(Float a, Float b, bool subtract) {
    check_float_ab;
    if (a.flag == TV_FLOAT_NAN) return a;
    if (b.flag == TV_FLOAT_NAN) return b;
    bool sa = a.sign, sb = b.sign != subtract;
    if (a.flag == TV_FLOAT_INF) return b.flag == TV_FLOAT_INF && sa != sb ? float_special(a, TV_FLOAT_NAN, false) : a;
    if (b.flag == TV_FLOAT_INF) return float_special(b, TV_FLOAT_INF, sb);
    int ea, eb;
    U128 ma = float_mant(a, &ea), mb = float_mant(b, &eb);
    if (u128_is_zero(ma) && u128_is_zero(mb)) return float_special(a, TV_FLOAT_NORMAL, sa && sb);
    if (u128_is_zero(ma)) {
        b.sign = sb;
        return b;
    }
    if (u128_is_zero(mb)) return a;

    int ua = 126 - u128_len(ma), ub = 126 - u128_len(mb);
    ma = u128_shl(ma, ua);
    mb = u128_shl(mb, ub);
    ea -= ua;
    eb -= ub;
    if (eb > ea || (eb == ea && u128_cmp(mb, ma) > 0)) {
        U128 mc = ma;
        ma = mb;
        mb = mc;
        int ec = ea;
        ea = eb;
        eb = ec;
        bool sc = sa;
        sa = sb;
        sb = sc;
    }
    bool sticky = u128_low_nonzero(mb, ea - eb);
    mb = u128_shr(mb, ea - eb);
    U128 r;
    if (sa != sb) {
        r = u128_sub(ma, mb);
        if (sticky) r = u128_sub(r, (U128){.hi = 0, .lo = 1});
        if (u128_is_zero(r) && !sticky) return float_special(a, TV_FLOAT_NORMAL, false);
    } else
        r = u128_add(ma, mb);
    return float_pack(a, sa, r, ea, sticky, NULL);
}
Float float_mul(Float a, Float b) {
    check_float_ab;
    if (a.flag == TV_FLOAT_NAN) return a;
    if (b.flag == TV_FLOAT_NAN) return b;
    bool sign = a.sign != b.sign;
    bool za = float_is_zero(a), zb = float_is_zero(b);
    if (a.flag == TV_FLOAT_INF || b.flag == TV_FLOAT_INF) {
        if (za || zb) return float_special(a, TV_FLOAT_NAN, false);
        return float_special(a, TV_FLOAT_INF, sign);
    }
    if (za || zb) return float_special(a, TV_FLOAT_NORMAL, sign);

    int ea, eb;
    U128 ma = float_mant(a, &ea), mb = float_mant(b, &eb);
    uint64_t w[4] = {0};
    U128 parts[4] = {u64_mul(ma.lo, mb.lo), u64_mul(ma.lo, mb.hi), u64_mul(ma.hi, mb.lo), u64_mul(ma.hi, mb.hi)};
    int at[4] = {0, 1, 1, 2};
    for (int k = 0; k < 4; k++) {
        uint64_t add[2] = {parts[k].lo, parts[k].hi};
        for (int j = 0; j < 2; j++)
            for (int i = at[k] + j; add[j] != 0 && i < 4; i++) {
                w[i] += add[j];
                add[j] = (uint64_t)(w[i] < add[j]);
            }
    }
    int len = w[3] != 0 ? 192 : 128;
    for (uint64_t t = w[len / 64]; t != 0; t >>= 1) len++;
    int s = len > 128 ? len - 128 : 0, k = s / 64, n = s % 64;
    U128 r = {.lo = w[k] >> n, .hi = w[k + 1] >> n};
    if (n != 0) {
        r.lo |= w[k + 1] << (64 - n);
        r.hi |= w[k + 2] << (64 - n);
    }
    bool sticky = (n != 0 && (w[k] & (((one_u64) << n) - 1)) != 0) || (k == 1 && w[0] != 0);
    return float_pack(a, sign, r, ea + eb + s, sticky, NULL);
}
Float float_div(Float a, Float b) {
    check_float_ab;
    if (a.flag == TV_FLOAT_NAN) return a;
    if (b.flag == TV_FLOAT_NAN) return b;
    bool sign = a.sign != b.sign;
    bool za = float_is_zero(a), zb = float_is_zero(b);
    if (a.flag == TV_FLOAT_INF) return b.flag == TV_FLOAT_INF ? float_special(a, TV_FLOAT_NAN, false) : float_special(a, TV_FLOAT_INF, sign);
    if (b.flag == TV_FLOAT_INF) return float_special(a, TV_FLOAT_NORMAL, sign);
    if (zb) return za ? float_special(a, TV_FLOAT_NAN, false) : float_special(a, TV_FLOAT_INF, sign);
    if (za) return float_special(a, TV_FLOAT_NORMAL, sign);

    int ea, eb;
    U128 ma = float_mant(a, &ea), mb = float_mant(b, &eb);
    int ua = 113 - u128_len(ma), ub = 113 - u128_len(mb);
    ma = u128_shl(ma, ua);
    mb = u128_shl(mb, ub);
    ea -= ua;
    eb -= ub;
    int k = float_precision[a.kind] + 2;
    U128 q = {.hi = 0, .lo = 0};
    for (int i = 0; i <= k; i++) {
        q = u128_shl(q, 1);
        if (u128_cmp(ma, mb) >= 0) {
            ma = u128_sub(ma, mb);
            q.lo |= 1;
        }
        ma = u128_shl(ma, 1);
    }
    return float_pack(a, sign, q, ea - eb - k, !u128_is_zero(ma), NULL);
}
Float float_neg(Float a) {
    check_float(a);
    a.sign = !a.sign;
    return a;
}

TVCompare float_cmp(Float a, Float b) {
    check_float_ab;
    if (a.flag == TV_FLOAT_NAN || b.flag == TV_FLOAT_NAN) return TV_UNORDERED;
    bool za = float_is_zero(a), zb = float_is_zero(b);
    if (za && zb) return TV_EQUAL;
    bool na = a.sign && !za, nb = b.sign && !zb;
    if (na != nb) return na ? TV_LESS : TV_GREATER;
    int c;
    if (a.flag == TV_FLOAT_INF || b.flag == TV_FLOAT_INF) {
        if (a.flag == b.flag)
            c = 0;
        else
            c = a.flag == TV_FLOAT_INF ? 1 : -1;
    } else if (a.exp != b.exp)
        c = a.exp < b.exp ? -1 : 1;
    else
        c = u128_cmp((U128){.hi = a.hi, .lo = a.lo}, (U128){.hi = b.hi, .lo = b.lo});
    if (na) c = -c;
    if (c == 0) return TV_EQUAL;
    return c < 0 ? TV_LESS : TV_GREATER;
}
bool float_is_zero(Float a) {
    check_float(a);
    return a.flag == TV_FLOAT_NORMAL && a.exp == 0 && a.hi == 0 && a.lo == 0;
}
Float float_cast(Float a, uint8_t count_of_bits) {
    check_float(a);
    Float fmt = float_format(count_of_bits);
    if (a.flag != TV_FLOAT_NORMAL) return float_special(fmt, a.flag, a.sign);
    int e;
    U128 m = float_mant(a, &e);
    return float_pack(fmt, a.sign, m, e, false, NULL);
}

Float integer_to_float(Integer a, uint8_t count_of_bits) {
    check_int(a);
    uint64_t mag = is_negative(a) ? 0 - a.value : a.value;
    return float_pack(float_format(count_of_bits), is_negative(a), (U128){.hi = 0, .lo = mag}, 0, false, NULL);
}
Integer float_to_integer(Float a, uint8_t count_of_bits, bool is_unsigned, TVStatus* status) {
    check_float(a);
    Integer zero = normalize_integer((Integer){.value = 0, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, is_unsigned), .is_unsigned = is_unsigned}, NULL);
    if (status) *status = TV_FLOAT_OUT_OF_RANGE;
    if (a.flag != TV_FLOAT_NORMAL) return zero;
    int e;
    U128 m = float_mant(a, &e);
    U128 t;
    if (e >= 0) {
        if (u128_len(m) + e > 64) return zero;
        t = u128_shl(m, e);
    } else {
        t = u128_shr(m, -e);
        if (t.hi != 0) return zero;
    }
    uint64_t mag = t.lo;
    bool neg = a.sign && mag != 0;
    uint64_t limit;
    if (is_unsigned) {
        if (neg) return zero;
        limit = UINT64_MAX >> (64 - count_of_bits);
    } else {
        limit = (one_u64 << (count_of_bits - 1)) - 1;
        if (neg) limit++;
    }
    if (mag > limit) return zero;
    if (status) *status = TV_OK;
    return normalize_integer((Integer){.value = neg ? 0 - mag : mag, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, is_unsigned), .is_unsigned = is_unsigned}, NULL);
}

Integer parse_literal_to_integer(const char* s, TVStatus* status) {
    static const uint8_t rank_bits[] = {INT_SIZE * 8, LONG_SIZE * 8, LONG_LONG_SIZE * 8};
    static const IntegerSourceType rank_signed[] = {SOURCE_TYPE_INT, SOURCE_TYPE_LONG, SOURCE_TYPE_LONG_LONG};
    static const IntegerSourceType rank_unsigned[] = {SOURCE_TYPE_UNSIGNED_INT, SOURCE_TYPE_UNSIGNED_LONG, SOURCE_TYPE_UNSIGNED_LONG_LONG};
    Integer r = {.value = 0, .count_of_bits = INT_SIZE * 8, .source_type = SOURCE_TYPE_INT, .is_unsigned = false};
    if (status) *status = TV_INVALID_LITERAL;

    unsigned base = 10;
    size_t i = 0;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        base = 16;
        i = 2;
    } else if (s[0] == '0' && (s[1] == 'b' || s[1] == 'B')) {
        base = 2;
        i = 2;
    } else if (s[0] == '0')
        base = 8;
    size_t digits_start = i;
    uint64_t v = 0;
    bool overflow = false;
    for (;; i++) {
        int d = hex_digit_value(s[i]);
        if (d < 0 || (unsigned)d >= base) break;
        if (v > (UINT64_MAX - (unsigned)d) / base) overflow = true;
        v = v * base + (unsigned)d;
    }
    if (i == digits_start) return r;

    bool u = false;
    int l = 0;
    while (true) {
        if ((s[i] == 'u' || s[i] == 'U') && !u) {
            u = true;
            i++;
        } else if ((s[i] == 'l' || s[i] == 'L') && l == 0) {
            l = 1;
            i++;
            if (s[i] == s[i - 1]) {
                l = 2;
                i++;
            }
        } else
            break;
    }
    if (s[i] != '\0')
        return r;

    r.value = v;
    r.count_of_bits = LONG_LONG_SIZE * 8;
    r.source_type = SOURCE_TYPE_UNSIGNED_LONG_LONG;
    r.is_unsigned = true;
    if (overflow) {
        if (status) *status = TV_OVERFLOW;
        return normalize_integer(r, NULL);
    }
    if (status) *status = TV_OK;
    for (int k = l; k < 3; k++) {
        uint64_t umax = UINT64_MAX >> (64 - rank_bits[k]);
        if (!u && v <= (umax >> 1)) {
            r.count_of_bits = rank_bits[k];
            r.source_type = rank_signed[k];
            r.is_unsigned = false;
            return r;
        }
        if ((u || base != 10) && v <= umax) {
            r.count_of_bits = rank_bits[k];
            r.source_type = rank_unsigned[k];
            return r;
        }
    }
    if (status) *status = TV_LITERAL_FORCED_UNSIGNED;
    return r;
}

typedef struct {
    uint32_t* d;
    size_t n, cap;
} BigInt;
static void big_trim(BigInt* b) {
    while (b->n > 0 && b->d[b->n - 1] == 0) b->n--;
}
static void big_mul_add(BigInt* b, uint32_t m, uint32_t add) {
    uint64_t carry = add;
    for (size_t i = 0; i < b->n; i++) {
        uint64_t t = (uint64_t)b->d[i] * m + carry;
        b->d[i] = (uint32_t)t;
        carry = t >> 32;
    }
    if (carry != 0) {
        assert(b->n < b->cap);
        b->d[b->n++] = (uint32_t)carry;
    }
}
static long long big_bitlen(const BigInt* b) {
    if (b->n == 0) return 0;
    long long n = (long long)(b->n - 1) * 32;
    for (uint32_t t = b->d[b->n - 1]; t != 0; t >>= 1) n++;
    return n;
}
static void big_shl(BigInt* b, long long bits) {
    if (b->n == 0 || bits == 0) return;
    size_t limbs = (size_t)bits / 32;
    unsigned r = (unsigned)bits % 32;
    assert(b->n + limbs + 1 <= b->cap);
    b->d[b->n + limbs] = 0;
    for (size_t i = b->n; i-- > 0;) {
        uint64_t v = (uint64_t)b->d[i] << r;
        b->d[i + limbs + 1] |= (uint32_t)(v >> 32);
        b->d[i + limbs] = (uint32_t)v;
    }
    for (size_t i = 0; i < limbs; i++) b->d[i] = 0;
    b->n += limbs + 1;
    big_trim(b);
}

static const size_t MAX_DIGITS = 12000;
static const long long QUOTIENT_BITS = 120;

Float parse_literal_to_float(const char* s, TVStatus* status) {
    Float r = float_format(DOUBLE_SIZE * 8);
    if (status) *status = TV_INVALID_LITERAL;

    bool is_hex = s[0] == '0' && (s[1] == 'x' || s[1] == 'X');
    int base = is_hex ? 16 : 10;
    size_t i = is_hex ? 2 : 0;
    size_t int_begin = i;
    while (hex_digit_value(s[i]) >= 0 && hex_digit_value(s[i]) < base) i++;
    size_t int_len = i - int_begin;
    bool has_point = s[i] == '.';
    if (has_point) i++;
    size_t frac_begin = i;
    while (hex_digit_value(s[i]) >= 0 && hex_digit_value(s[i]) < base) i++;
    size_t frac_len = i - frac_begin;
    if (int_len + frac_len == 0) return r;

    long long exp10 = 0;
    bool has_exp = is_hex ? (s[i] == 'p' || s[i] == 'P') : (s[i] == 'e' || s[i] == 'E');
    if (has_exp) {
        i++;
        bool neg = s[i] == '-';
        if (s[i] == '+' || s[i] == '-') i++;
        if (s[i] < '0' || s[i] > '9') return r;
        for (; s[i] >= '0' && s[i] <= '9'; i++)
            if (exp10 < 1000000) exp10 = exp10 * 10 + (s[i] - '0');
        if (neg) exp10 = -exp10;
    }
    if (is_hex ? !has_exp : !has_point && !has_exp) return r;

    uint8_t bits = DOUBLE_SIZE * 8;
    FloatSourceType source_type = SOURCE_TYPE_DOUBLE;
    if (s[i] == 'f' || s[i] == 'F') {
        bits = FLOAT_SIZE * 8;
        source_type = SOURCE_TYPE_FLOAT;
        i++;
    } else if (s[i] == 'l' || s[i] == 'L') {
        bits = LONG_DOUBLE_BITS;
        source_type = SOURCE_TYPE_LONG_DOUBLE;
        i++;
    }
    if (s[i] != '\0') return r;
    r = float_format(bits);
    r.source_type = source_type;

    TVStatus st = TV_OK;
#define DIGIT_CHAR(k) s[(k) < int_len ? int_begin + (k) : frac_begin + (k) - int_len]
    if (is_hex) {
        U128 m = {.hi = 0, .lo = 0};
        long long e = exp10;
        bool sticky = false;
        for (size_t k = 0; k < int_len + frac_len; k++) {
            int d = hex_digit_value(DIGIT_CHAR(k));
            if ((m.hi >> 56) == 0) {
                m = u128_shl(m, 4);
                m.lo |= (uint64_t)d;
                if (k >= int_len) e -= 4;
            } else {
                sticky = sticky || d != 0;
                if (k < int_len) e += 4;
            }
        }
        if (e > 2000000) e = 2000000;
        if (e < -2000000) e = -2000000;
        r = float_pack(r, false, m, (int)e, sticky, &st);
    } else {
        size_t total = int_len + frac_len, first = 0, last = total;
        while (first < total && DIGIT_CHAR(first) == '0') first++;
        while (last > first && DIGIT_CHAR(last - 1) == '0') last--;
        size_t nd = last - first;
        long long e = nd == 0 ? 0 : exp10 - (long long)frac_len + (long long)(total - last);
        static const int exact_pow10[] = {[FLOAT_KIND_32] = 10, [FLOAT_KIND_64] = 22, [FLOAT_KIND_80] = 27, [FLOAT_KIND_128] = 48};
        long long abs_e = e < 0 ? -e : e;
        U128 D = {.hi = 0, .lo = 0};
        bool fast = nd <= 38 && abs_e <= exact_pow10[r.kind];
        for (size_t k = first; fast && k < last; k++)
            D = u128_add(u128_add(u128_shl(D, 3), u128_shl(D, 1)), (U128){.hi = 0, .lo = (uint64_t)(DIGIT_CHAR(k) - '0')});
        fast = fast && u128_len(D) <= float_precision[r.kind];
        bool dropped = nd > MAX_DIGITS;
        if (dropped) {
            e += (long long)(nd - MAX_DIGITS) - 1;
            last = first + MAX_DIGITS;
            nd = MAX_DIGITS + 1;
        }
        long long mag10 = e + (long long)nd;
        if (fast) {
            U128 p5 = {.hi = 0, .lo = 1};
            for (long long k = 0; k < abs_e; k++) p5 = u128_add(u128_shl(p5, 2), p5);
            Float dv = float_pack(r, false, D, 0, false, NULL), pv = float_pack(r, false, p5, (int)abs_e, false, NULL);
            r = e >= 0 ? float_mul(dv, pv) : float_div(dv, pv);
        } else if (mag10 > 5000) {
            r = float_special(r, TV_FLOAT_INF, false);
            st = TV_FLOAT_OUT_OF_RANGE;
        } else if (mag10 < -5000) {
            st = TV_FLOAT_UNDERFLOW;
        } else {
            long long n_bits = (long long)(e >= 0 ? mag10 : (long long)nd) * 3322 / 1000 + 2;
            long long b_bits = (e >= 0 ? 0 : -e * 3322 / 1000) + 2;
            size_t cap = (size_t)((n_bits > b_bits ? n_bits : b_bits) + QUOTIENT_BITS + 64) / 32 + 2;
            uint32_t* mem = malloc(2 * cap * sizeof(uint32_t));
            if (mem == NULL) {
                fprintf(stderr, "[target Fatal] at <parse_literal_to_float>: Cannot allocate memory\n");
                abort();
            }
            BigInt N = {.d = mem, .n = 0, .cap = cap}, B = {.d = mem + cap, .n = 0, .cap = cap};
            for (size_t k = first; k < last;) {
                uint32_t chunk = 0, scale = 1;
                for (; k < last && scale < 1000000000u; k++, scale *= 10) chunk = chunk * 10 + (uint32_t)(DIGIT_CHAR(k) - '0');
                big_mul_add(&N, scale, chunk);
            }
            if (dropped) big_mul_add(&N, 10, 1);
            B.d[0] = 1;
            B.n = 1;
            for (long long k = 0, n = e >= 0 ? e : -e; k < n; k += 9) {
                uint32_t m = 1;
                for (long long j = k; j < n && j < k + 9; j++) m *= 10;
                big_mul_add(e >= 0 ? &N : &B, m, 0);
            }
            long long k = big_bitlen(&B) - big_bitlen(&N);
            big_shl(k >= 0 ? &N : &B, k >= 0 ? k : -k);
            U128 q = {.hi = 0, .lo = 0};
            for (int bit = 0; bit <= QUOTIENT_BITS; bit++) {
                size_t top = N.n;
                if (N.n == B.n)
                    while (top > 0 && N.d[top - 1] == B.d[top - 1]) top--;
                q = u128_shl(q, 1);
                if (N.n > B.n || (N.n == B.n && (top == 0 || N.d[top - 1] > B.d[top - 1]))) {
                    uint64_t borrow = 0;
                    for (size_t j = 0; j < N.n; j++) {
                        uint64_t t = (uint64_t)N.d[j] - (j < B.n ? B.d[j] : 0) - borrow;
                        N.d[j] = (uint32_t)t;
                        borrow = (t >> 63) & 1;
                    }
                    big_trim(&N);
                    q.lo |= 1;
                }
                big_shl(&N, 1);
            }
            bool sticky = N.n != 0;
            free(mem);
            r = float_pack(r, false, q, (int)(-k - QUOTIENT_BITS), sticky, &st);
        }
    }
#undef DIGIT_CHAR
    if (status) *status = st;
    return r;
}

CharLiteral read_source_char(const char* s, size_t* pos, StringCharEscapeResult* result) {
    *result = ESC_OK;
    unsigned char b = (unsigned char)s[*pos];
    if (b != '\\') {
        ++*pos;
        if (b < 0x80 || TARGET_EXEC_CHARSET == CHARSET_ASCII) return (CharLiteral){.value = b, .is_raw = b >= 0x80};
        int n;
        uint32_t v, min;
        if (b >= 0xC2 && b <= 0xDF) {
            n = 1;
            v = b & 0x1F;
            min = 0x80;
        } else if (b >= 0xE0 && b <= 0xEF) {
            n = 2;
            v = b & 0x0F;
            min = 0x800;
        } else if (b >= 0xF0 && b <= 0xF4) {
            n = 3;
            v = b & 0x07;
            min = 0x10000;
        } else
            return (CharLiteral){.value = b, .is_raw = true};
        for (int i = 0; i < n; i++) {
            unsigned char t = (unsigned char)s[*pos + (size_t)i];
            if ((t & 0xC0) != 0x80) return (CharLiteral){.value = b, .is_raw = true};
            v = (v << 6) | (t & 0x3F);
        }
        if (v < min || (v >= 0xD800 && v <= 0xDFFF) || v > 0x10FFFF)
            return (CharLiteral){.value = b, .is_raw = true};
        *pos += (size_t)n;
        return (CharLiteral){.value = v, .is_raw = false};
    }

    ++*pos;
    char c = s[*pos];
    if (c == '\0') {
        *result = ESC_UNKNOWN;
        return (CharLiteral){.value = '\\', .is_raw = false};
    }
    ++*pos;
    switch (c) {
        case 'a': return (CharLiteral){.value = 7, .is_raw = false};
        case 'b': return (CharLiteral){.value = 8, .is_raw = false};
        case 'f': return (CharLiteral){.value = 12, .is_raw = false};
        case 'n': return (CharLiteral){.value = 10, .is_raw = false};
        case 'r': return (CharLiteral){.value = 13, .is_raw = false};
        case 't': return (CharLiteral){.value = 9, .is_raw = false};
        case 'v': return (CharLiteral){.value = 11, .is_raw = false};
        case '\\':
        case '\'':
        case '"':
        case '?':
            return (CharLiteral){.value = (unsigned char)c, .is_raw = false};
        case 'e':
        case 'E':
            *result = ESC_NON_STANDARD;
            return (CharLiteral){.value = 27, .is_raw = false};
        case '(':
        case '{':
        case '[':
        case '%':
            *result = ESC_NON_STANDARD;
            return (CharLiteral){.value = (unsigned char)c, .is_raw = false};
        case 'u':
        case 'U': {
            int digits = c == 'u' ? 4 : 8;
            uint32_t v = 0;
            int i = 0;
            for (; i < digits && hex_digit_value(s[*pos]) >= 0; i++, ++*pos)
                v = v * 16 + (uint32_t)hex_digit_value(s[*pos]);
            if (i < digits)
                *result = ESC_UCN_INCOMPLETE;
            else if (is_invalid_ucn(v))
                *result = ESC_UCN_INVALID;
            else if ((1) && TARGET_EXEC_CHARSET == CHARSET_ASCII && v >= 0x80)  // (1) for stop clangd 'not executed' warning
                *result = ESC_UCN_UNSUPPORTED;
            return (CharLiteral){.value = v, .is_raw = false};
        }
        case 'x': {
            if (hex_digit_value(s[*pos]) < 0) {
                *result = ESC_NO_HEX_DIGITS;
                return (CharLiteral){.value = 0, .is_raw = true};
            }
            uint32_t v = 0;
            for (; hex_digit_value(s[*pos]) >= 0; ++*pos) {
                v = v * 16 + (uint32_t)hex_digit_value(s[*pos]);
                if (v > TARGET_UNSIGNED_CHAR_MAX) {
                    *result = ESC_HEX_OUT_OF_RANGE;
                    v &= TARGET_UNSIGNED_CHAR_MAX;
                }
            }
            return (CharLiteral){.value = v, .is_raw = true};
        }
        default: {
            if (c < '0' || c > '7') {
                *result = ESC_UNKNOWN;
                return (CharLiteral){.value = (unsigned char)c, .is_raw = (unsigned char)c >= 0x80};
            }
            uint32_t v = (uint32_t)(c - '0');
            for (int i = 0; i < 2 && s[*pos] >= '0' && s[*pos] <= '7'; i++, ++*pos)
                v = v * 8 + (uint32_t)(s[*pos] - '0');
            if (v > TARGET_UNSIGNED_CHAR_MAX) *result = ESC_OCT_OUT_OF_RANGE;
            return (CharLiteral){.value = v & TARGET_UNSIGNED_CHAR_MAX, .is_raw = true};
        }
    }
}
size_t encode_literal_char(CharLiteral c, unsigned char out[4]) {
    uint32_t v = c.value;
    size_t n = 0;
    switch (TARGET_EXEC_CHARSET) {
        case CHARSET_ASCII:
            for (int shift = 24; shift >= 0; shift -= 8)
                if ((v >> shift) != 0 || shift == 0) out[n++] = (unsigned char)(v >> shift);
            break;
        case CHARSET_UTF8:
            if (c.is_raw || v < 0x80) {
                out[n++] = (unsigned char)v;
            } else if (v < 0x800) {
                out[n++] = (unsigned char)(0xC0 | (v >> 6));
                out[n++] = (unsigned char)(0x80 | (v & 0x3F));
            } else if (v < 0x10000) {
                out[n++] = (unsigned char)(0xE0 | (v >> 12));
                out[n++] = (unsigned char)(0x80 | ((v >> 6) & 0x3F));
                out[n++] = (unsigned char)(0x80 | (v & 0x3F));
            } else {
                out[n++] = (unsigned char)(0xF0 | (v >> 18));
                out[n++] = (unsigned char)(0x80 | ((v >> 12) & 0x3F));
                out[n++] = (unsigned char)(0x80 | ((v >> 6) & 0x3F));
                out[n++] = (unsigned char)(0x80 | (v & 0x3F));
            }
            break;
        case CHARSET_UTF16:
            if (c.is_raw || v < 0x10000) {
                for (int k = 0; k < 2; k++)
                    out[n++] = (unsigned char)(v >> ((TARGET_IS_BIG_ENDIAN ? (1 - k) : k) * 8));
            } else {
                int u = 0xD800 | ((v - 0x10000) >> 10);
                for (int k = 0; k < 2; k++)
                    out[n++] = (unsigned char)(u >> ((TARGET_IS_BIG_ENDIAN ? (1 - k) : k) * 8));
                u = 0xDC00 | ((v - 0x10000) & 0x3FF);
                for (int k = 0; k < 2; k++)
                    out[n++] = (unsigned char)(u >> ((TARGET_IS_BIG_ENDIAN ? (1 - k) : k) * 8));
            }
            break;
        case CHARSET_UTF32:
            for (int k = 0; k < 4; k++)
                out[n++] = (unsigned char)(v >> ((TARGET_IS_BIG_ENDIAN ? (3 - k) : k) * 8));
            break;
        default:
            assert(false);
            break;
    }
    return n;
}
int decode_char_literal(const char* s, bool* has_error, void report_error(StringCharEscapeResult result, size_t pos, void* ctx), void* ctx) {
    unsigned int acc = 0;
    size_t count = 0;
    size_t index = 0;
    if (s[index] == '\'') index++;
    bool has_quote = index > 0;

    bool error = false;
    while (s[index] != '\0') {
        if (s[index] == '\'' && has_quote) {
            index++;
            has_quote = false;
            break;
        }
        size_t pos = index;
        StringCharEscapeResult err = ESC_OK;
        CharLiteral c = read_source_char(s, &index, &err);
        if (err != ESC_OK) report_error(err, pos, ctx);
        if (is_error_escape(err)) {
            error = true;
            continue;
        }
        unsigned char bytes[4];
        size_t n = encode_literal_char(c, bytes);
        for (size_t k = 0; k < n; k++, count++) acc = (acc << (CHAR_SIZE * 8)) | bytes[k];
    }
    if (has_quote) {
        report_error(LITERAL_NOT_TERMINATED, index, ctx);
        error = true;
    }
    assert(s[index] == '\0');

    if (!error && count == 0) {
        report_error(CHAR_EMPTY, 0, ctx);
        error = true;
    } else if (count > 1)
        report_error(count > INT_SIZE ? CHAR_TOO_LONG : CHAR_MULTI, 0, ctx);

    *has_error = error;
    if (error) return 0;
    return normalize_char(acc, count);
}
StringLiteral decode_string_literal(const char* s, void report_error(StringCharEscapeResult result, size_t pos, void* ctx), void* ctx) {
    char* result = malloc(4 * strlen(s) + 1);
    if (result == NULL) {
        fprintf(stderr, "[target Fatal] at <decode_string_literal>: Cannot allocate memory\n");
        abort();
    }
    size_t index = 0;
    size_t length = 0;
    if (s[index] == '"') index++;
    bool has_quote = index > 0;

    bool has_error = false;
    while (s[index] != '\0') {
        if (s[index] == '"' && has_quote) {
            index++;
            has_quote = false;
            break;
        }
        size_t pos = index;
        StringCharEscapeResult error = ESC_OK;
        CharLiteral c = read_source_char(s, &index, &error);
        if (error != ESC_OK) report_error(error, pos, ctx);
        if (is_error_escape(error)) {
            has_error = true;
            continue;
        }
        unsigned char bytes[4];
        size_t n = encode_literal_char(c, bytes);
        for (size_t k = 0; k < n; k++) result[length++] = (char)bytes[k];
    }
    if (has_quote) {
        report_error(LITERAL_NOT_TERMINATED, index, ctx);
        has_error = true;
    }
    assert(s[index] == '\0');

    if (has_error) {
        free(result);
        return (StringLiteral){.data = NULL, .length = 0};
    }
    result[length] = '\0';
    char* data = alloc_memory(length + 1, false);
    memcpy(data, result, length + 1);
    free(result);
    return (StringLiteral){.data = data, .length = length};
}

const char* escape_message(StringCharEscapeResult result) {
    switch (result) {
        case ESC_OK: return NULL;
        case ESC_UNKNOWN: return "Unknown escape sequence";
        case ESC_NON_STANDARD: return "Non-standard escape sequence";
        case ESC_NO_HEX_DIGITS: return "Hexadecimal escape sequence has no digits";
        case ESC_HEX_OUT_OF_RANGE: return "Hexadecimal escape sequence is out of range";
        case ESC_OCT_OUT_OF_RANGE: return "Octal escape sequence is out of range";
        case ESC_UCN_INCOMPLETE: return "Universal character name is incomplete";
        case ESC_UCN_INVALID: return "Universal character name is invalid";
        case ESC_UCN_UNSUPPORTED: return "Universal character name is not supported in the current execution character set";
        case LITERAL_NOT_TERMINATED: return "String or character literal is not terminated";
        case CHAR_EMPTY: return "Character literal is empty";
        case CHAR_MULTI: return "Character literal has multiple characters";
        case CHAR_TOO_LONG: return "Character literal is too long for the target character type";
        default: assert(false); return NULL;
    }
}
