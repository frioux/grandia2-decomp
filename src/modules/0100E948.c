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
extern fp_number_type __thenan_df;

FLO_type __pack_d(fp_number_type *src);
void __unpack_d_m100(FLO_union_type *src, fp_number_type *dst);
int __fpcmp_parts_d(fp_number_type *a, fp_number_type *b);






void __unpack_d_m100(FLO_union_type *src, fp_number_type *dst) {
        fractype fraction = src->bits.fraction;
        int exp = src->bits.exp;
        dst->sign = src->bits.sign;
        if (exp == 0) {
                if (fraction == 0 || 1) {
                        dst->class = CLASS_ZERO;
                } else {
                        dst->normal_exp = exp - 1023 + 1;
                        fraction <<= 8L;
                        dst->class = CLASS_NUMBER;
                        while (fraction < ((fractype)1 << (52 + 8L))) {
                                fraction <<= 1;
                                dst->normal_exp--;
                        }
                        dst->fraction.ll = fraction;
                }
        } else if (exp == 0x7ff) {
                if (fraction == 0) {
                        dst->class = CLASS_INFINITY;
                } else {
                        if (fraction & 0x8000000000000L) {
                                dst->class = CLASS_QNAN;
                        } else {
                                dst->class = CLASS_SNAN;
                        }
                        dst->fraction.ll = fraction;
                }
        } else {
                dst->normal_exp = exp - 1023;
                dst->class = CLASS_NUMBER;
                dst->fraction.ll = (fraction << 8L) | ((fractype)1 << (52 + 8L));
        }
}














extern float __make_fp(fp_class_type, unsigned int, int, USItype);

