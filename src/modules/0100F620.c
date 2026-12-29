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
void __unpack_f_m100(FLO_union_type *src, fp_number_type *dst);
int __fpcmp_parts_f(fp_number_type *a, fp_number_type *b);






void __unpack_f_m100(FLO_union_type *src, fp_number_type *dst) {
        fractype fraction = src->bits.fraction;
        int exp = src->bits.exp;
        dst->sign = src->bits.sign;
        if (exp == 0) {
                if (fraction == 0 || 1) {
                        dst->class = CLASS_ZERO;
                } else {
                        dst->normal_exp = exp - 127 + 1;
                        fraction <<= 7;
                        dst->class = CLASS_NUMBER;
                        while (fraction < ((fractype)1 << (23 + 7))) {
                                fraction <<= 1;
                                dst->normal_exp--;
                        }
                        dst->fraction.ll = fraction;
                }
        } else if (exp == 0xff) {
                if (fraction == 0) {
                        dst->class = CLASS_INFINITY;
                } else {
                        if (fraction & 0x100000) {
                                dst->class = CLASS_QNAN;
                        } else {
                                dst->class = CLASS_SNAN;
                        }
                        dst->fraction.ll = fraction;
                }
        } else {
                dst->normal_exp = exp - 127;
                dst->class = CLASS_NUMBER;
                dst->fraction.ll = (fraction << 7) | ((fractype)1 << (23 + 7));
        }
}














extern double __make_dp(fp_class_type, unsigned int, int, UDItype);

