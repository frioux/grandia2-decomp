/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#pragma O2
#include "common.h"

typedef unsigned int USItype;
typedef int SItype;
typedef unsigned long UDItype;
typedef float FLO_type;
typedef USItype fractype;
typedef SItype intfrac;
typedef enum {
        CLASS_SNAN,
        CLASS_QNAN,
        CLASS_ZERO,
        CLASS_NUMBER,
        CLASS_INFINITY
} fp_class_type;
typedef struct {
        fp_class_type class;
        unsigned int sign;
        int normal_exp;
        union {
                fractype ll;
        } fraction;
} fp_number_type;
typedef union {
        FLO_type value;
        struct {
                fractype fraction:23 __attribute__((packed));
                unsigned int exp:8 __attribute__((packed));
                unsigned int sign:1 __attribute__((packed));
        } bits;
} FLO_union_type;
extern fp_number_type __thenan_sf;

FLO_type __pack_f(fp_number_type *src);
void __unpack_f(FLO_union_type *src, fp_number_type *dst);
int __fpcmp_parts_f_m100(fp_number_type *a, fp_number_type *b);

static inline int isnan(fp_number_type *x) {
        return x->class == CLASS_SNAN || x->class == CLASS_QNAN;
}

static inline int isinf(fp_number_type *x) {
        return x->class == CLASS_INFINITY;
}

static inline int iszero(fp_number_type *x) {
        return x->class == CLASS_ZERO;
}

static inline fp_number_type *nan(void) {
        return &__thenan_sf;
}






static inline fp_number_type *fpmul_parts(fp_number_type *a, fp_number_type *b, fp_number_type *tmp) {
        fractype high;
        fractype low;
        if (isnan(a)) {
                a->sign = a->sign != b->sign;
                return a;
        }
        if (isnan(b)) {
                b->sign = a->sign != b->sign;
                return b;
        }
        if (isinf(a)) {
                if (iszero(b)) {
                        return nan();
                }
                a->sign = a->sign != b->sign;
                return a;
        }
        if (isinf(b)) {
                if (iszero(a)) {
                        return nan();
                }
                b->sign = a->sign != b->sign;
                return b;
        }
        if (iszero(a)) {
                a->sign = a->sign != b->sign;
                return a;
        }
        if (iszero(b)) {
                b->sign = a->sign != b->sign;
                return b;
        }
        {
                UDItype answer = (UDItype)a->fraction.ll * (UDItype)b->fraction.ll;
                high = answer >> 32;
                low = answer;
        }
        tmp->normal_exp = a->normal_exp + b->normal_exp + 32 - (23 + 7);
        tmp->sign = a->sign != b->sign;
        while (high >= ((fractype)1 << (23 + 1 + 7))) {
                tmp->normal_exp++;
                if (high & 1) {
                        low >>= 1;
                        low |= 0x80000000;
                }
                high >>= 1;
        }
        while (high < ((fractype)1 << (23 + 7))) {
                tmp->normal_exp--;
                high <<= 1;
                if (low & 0x80000000) {
                        high |= 1;
                }
                low <<= 1;
        }
        if ((high & 0x7f) == 0x40) {
                if (high & (1 << 7)) {
                        high += 0x3f + 1;
                } else if (low) {
                        high += 0x3f + 1;
                }
        }
        tmp->fraction.ll = high;
        tmp->class = CLASS_NUMBER;
        return tmp;
}


static inline fp_number_type *fpdiv_parts(fp_number_type *a, fp_number_type *b) {
        fractype bit;
        fractype numerator;
        fractype denominator;
        fractype quotient;
        if (isnan(a)) {
                return a;
        }
        if (isnan(b)) {
                return b;
        }
        a->sign = a->sign ^ b->sign;
        if (isinf(a) || iszero(a)) {
                if (a->class == b->class) {
                        return nan();
                }
                return a;
        }
        if (isinf(b)) {
                a->fraction.ll = 0;
                a->normal_exp = 0;
                return a;
        }
        if (iszero(b)) {
                a->class = CLASS_INFINITY;
                return a;
        }
        a->normal_exp = a->normal_exp - b->normal_exp;
        numerator = a->fraction.ll;
        denominator = b->fraction.ll;
        if (numerator < denominator) {
                numerator *= 2;
                a->normal_exp--;
        }
        bit = ((fractype)1 << (23 + 7));
        quotient = 0;
        while (bit) {
                if (numerator >= denominator) {
                        quotient |= bit;
                        numerator -= denominator;
                }
                bit >>= 1;
                numerator *= 2;
        }
        if ((quotient & 0x7f) == 0x40) {
                if (quotient & (1 << 7)) {
                        quotient += 0x3f + 1;
                } else if (numerator) {
                        quotient += 0x3f + 1;
                }
        }
        a->fraction.ll = quotient;
        return a;
}


int __fpcmp_parts_f_m100(fp_number_type *a, fp_number_type *b) {
        if (isnan(a) || isnan(b)) {
                return 1;
        }
        if (isinf(a) && isinf(b)) {
                return b->sign - a->sign;
        }
        if (isinf(a)) {
                return a->sign ? -1 : 1;
        }
        if (isinf(b)) {
                return b->sign ? 1 : -1;
        }
        if (iszero(a) && iszero(b)) {
                return 0;
        }
        if (iszero(a)) {
                return b->sign ? 1 : -1;
        }
        if (iszero(b)) {
                return a->sign ? -1 : 1;
        }
        if (a->sign != b->sign) {
                return a->sign ? -1 : 1;
        }
        if (a->normal_exp > b->normal_exp) {
                return a->sign ? -1 : 1;
        }
        if (a->normal_exp < b->normal_exp) {
                return a->sign ? 1 : -1;
        }
        if (a->fraction.ll > b->fraction.ll) {
                return a->sign ? -1 : 1;
        }
        if (a->fraction.ll < b->fraction.ll) {
                return a->sign ? 1 : -1;
        }
        return 0;
}






extern double __make_dp(fp_class_type, unsigned int, int, UDItype);

