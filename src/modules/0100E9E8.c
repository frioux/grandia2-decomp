/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#pragma O2
#include "common.h"

typedef unsigned int USItype;
typedef int SItype;
typedef unsigned long UDItype;
typedef double FLO_type;
typedef UDItype fractype;
typedef long intfrac;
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
                fractype fraction:52 __attribute__((packed));
                unsigned int exp:11 __attribute__((packed));
                unsigned int sign:1 __attribute__((packed));
        } bits;
} FLO_union_type;
extern fp_number_type __thenan_df_m100;

FLO_type __pack_d(fp_number_type *src);
void __unpack_d(FLO_union_type *src, fp_number_type *dst);
int __fpcmp_parts_d(fp_number_type *a, fp_number_type *b);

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
        return &__thenan_df_m100;
}



fp_number_type *__fpadd_parts_d_m100(fp_number_type *a, fp_number_type *b, fp_number_type *tmp) {
        intfrac tfraction;
        int a_normal_exp;
        int b_normal_exp;
        fractype a_fraction;
        fractype b_fraction;
        if (isnan(a)) {
                return a;
        }
        if (isnan(b)) {
                return b;
        }
        if (isinf(a)) {
                if (isinf(b) && a->sign != b->sign) {
                        return nan();
                }
                return a;
        }
        if (isinf(b)) {
                return b;
        }
        if (iszero(b)) {
                if (iszero(a)) {
                        *tmp = *a;
                        tmp->sign = a->sign & b->sign;
                        return tmp;
                }
                return a;
        }
        if (iszero(a)) {
                return b;
        }
        {
                int diff;
                a_normal_exp = a->normal_exp;
                b_normal_exp = b->normal_exp;
                a_fraction = a->fraction.ll;
                b_fraction = b->fraction.ll;
                diff = a_normal_exp - b_normal_exp;
                if (diff < 0) {
                        diff = -diff;
                }
                if (diff < 64) {
                        while (a_normal_exp > b_normal_exp) {
                                b_normal_exp++;
                                { b_fraction = (b_fraction & 1) | (b_fraction >> 1); };
                        }
                        while (b_normal_exp > a_normal_exp) {
                                a_normal_exp++;
                                { a_fraction = (a_fraction & 1) | (a_fraction >> 1); };
                        }
                } else {
                        if (a_normal_exp > b_normal_exp) {
                                b_normal_exp = a_normal_exp;
                                b_fraction = 0;
                        } else {
                                a_normal_exp = b_normal_exp;
                                a_fraction = 0;
                        }
                }
        }
        if (a->sign != b->sign) {
                if (a->sign) {
                        tfraction = -a_fraction + b_fraction;
                } else {
                        tfraction = a_fraction - b_fraction;
                }
                if (tfraction >= 0) {
                        tmp->sign = 0;
                        tmp->normal_exp = a_normal_exp;
                        tmp->fraction.ll = tfraction;
                } else {
                        tmp->sign = 1;
                        tmp->normal_exp = a_normal_exp;
                        tmp->fraction.ll = -tfraction;
                }
                while (tmp->fraction.ll < ((fractype)1 << (52 + 8L)) && tmp->fraction.ll) {
                        tmp->fraction.ll <<= 1;
                        tmp->normal_exp--;
                }
        } else {
                tmp->sign = a->sign;
                tmp->normal_exp = a_normal_exp;
                tmp->fraction.ll = a_fraction + b_fraction;
        }
        tmp->class = CLASS_NUMBER;
        if (tmp->fraction.ll >= ((fractype)1 << (52 + 1 + 8L))) {
                { tmp->fraction.ll = (tmp->fraction.ll & 1) | (tmp->fraction.ll >> 1); };
                tmp->normal_exp++;
        }
        return tmp;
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
                fractype nl = a->fraction.ll & 0xffffffff;
                fractype nh = a->fraction.ll >> 32;
                fractype ml = b->fraction.ll & 0xffffffff;
                fractype mh = b->fraction.ll >> 32;
                fractype pp_ll = ml * nl;
                fractype pp_hl = mh * nl;
                fractype pp_lh = ml * nh;
                fractype pp_hh = mh * nh;
                fractype res2 = 0;
                fractype res0 = 0;
                fractype ps_hh__ = pp_hl + pp_lh;
                if (ps_hh__ < pp_hl) {
                        res2 += (fractype)1 << 32;
                }
                pp_hl = (ps_hh__ << 32) & 0xffffffff00000000L;
                res0 = pp_ll + pp_hl;
                if (res0 < pp_ll) {
                        res2++;
                }
                res2 += ((ps_hh__ >> 32) & 0xffffffffL) + pp_hh;
                high = res2;
                low = res0;
        }
        tmp->normal_exp = a->normal_exp + b->normal_exp + 64 - (52 + 8L);
        tmp->sign = a->sign != b->sign;
        while (high >= ((fractype)1 << (52 + 1 + 8L))) {
                tmp->normal_exp++;
                if (high & 1) {
                        low >>= 1;
                        low |= 0x8000000000000000L;
                }
                high >>= 1;
        }
        while (high < ((fractype)1 << (52 + 8L))) {
                tmp->normal_exp--;
                high <<= 1;
                if (low & 0x8000000000000000L) {
                        high |= 1;
                }
                low <<= 1;
        }
        if ((high & 0xff) == 0x80) {
                if (high & (1 << 8L)) {
                        high += 0x7f + 1;
                } else if (low) {
                        high += 0x7f + 1;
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
        bit = ((fractype)1 << (52 + 8L));
        quotient = 0;
        while (bit) {
                if (numerator >= denominator) {
                        quotient |= bit;
                        numerator -= denominator;
                }
                bit >>= 1;
                numerator *= 2;
        }
        if ((quotient & 0xff) == 0x80) {
                if (quotient & (1 << 8L)) {
                        quotient += 0x7f + 1;
                } else if (numerator) {
                        quotient += 0x7f + 1;
                }
        }
        a->fraction.ll = quotient;
        return a;
}








extern float __make_fp(fp_class_type, unsigned int, int, USItype);

