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

FLO_type __pack_d_m100(fp_number_type *src);
void __unpack_d_m100(FLO_union_type *src, fp_number_type *dst);
int __fpcmp_parts_d(fp_number_type *a, fp_number_type *b);








FLO_type __adddf3_m100(FLO_type arg_a, FLO_type arg_b) {
        fp_number_type a;
        fp_number_type b;
        fp_number_type tmp;
        fp_number_type *res;
        __unpack_d_m100((FLO_union_type *)&arg_a, &a);
        __unpack_d_m100((FLO_union_type *)&arg_b, &b);
        res = __fpadd_parts_d_m100(&a, &b, &tmp);
        return __pack_d_m100(res);
}












extern float __make_fp(fp_class_type, unsigned int, int, USItype);

