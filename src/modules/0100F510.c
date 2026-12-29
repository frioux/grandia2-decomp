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

FLO_type __pack_f_m100(fp_number_type *src);
void __unpack_f(FLO_union_type *src, fp_number_type *dst);
int __fpcmp_parts_f(fp_number_type *a, fp_number_type *b);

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

FLO_type __pack_f_m100(fp_number_type *src) {
        FLO_union_type dst;
        fractype fraction = src->fraction.ll;
        int sign = src->sign;
        int exp = 0;
        if (isnan(src)) {
                exp = 0xff;
                fraction |= 0x100000;
        } else if (isinf(src)) {
                exp = 0xff;
                fraction = 0;
        } else if (iszero(src)) {
                exp = 0;
                fraction = 0;
        } else if (fraction == 0) {
                exp = 0;
        } else {
                if (src->normal_exp < (-(127) + 1)) {
                        int shift = (-(127) + 1) - src->normal_exp;
                        exp = 0;
                        if (shift > 32 - 7) {
                                fraction = 0;
                        } else {
                                fraction >>= shift;
                        }
                        fraction >>= 7;
                } else if (src->normal_exp > 127) {
                        exp = 0xff;
                        fraction = 0;
                } else {
                        exp = src->normal_exp + 127;
                        if ((fraction & 0x7f) == 0x40) {
                                if (fraction & (1 << 7)) {
                                        fraction += 0x3f + 1;
                                }
                        } else {
                                fraction += 0x3f;
                        }
                        if (fraction >= ((fractype)1 << (23 + 1 + 7))) {
                                fraction >>= 1;
                                exp += 1;
                        }
                        fraction >>= 7;
                }
        }
        dst.bits.fraction = fraction;
        dst.bits.exp = exp;
        dst.bits.sign = sign;
        return dst.value;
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








extern double __make_dp(fp_class_type, unsigned int, int, UDItype);

