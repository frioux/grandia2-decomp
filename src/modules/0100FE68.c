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
















FLO_type __floatsisf_m100(SItype arg_a) {
        fp_number_type in;
        in.class = CLASS_NUMBER;
        in.sign = arg_a < 0;
        if (!arg_a) {
                in.class = CLASS_ZERO;
        } else {
                in.normal_exp = 23 + 7;
                if (in.sign) {
                        if (arg_a == (SItype)0x80000000) {
                                return -2147483648.0;
                        }
                        in.fraction.ll = -arg_a;
                } else {
                        in.fraction.ll = arg_a;
                }
                while (in.fraction.ll < ((fractype)1 << (23 + 7))) {
                        in.fraction.ll <<= 1;
                        in.normal_exp -= 1;
                }
        }
        return __pack_f_m100(&in);
}




extern double __make_dp(fp_class_type, unsigned int, int, UDItype);

