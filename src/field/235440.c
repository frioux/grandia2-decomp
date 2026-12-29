/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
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
void D_00234B78(FLO_union_type *src, fp_number_type *dst);
int D_00235328(fp_number_type *a, fp_number_type *b);















SItype __cmpdf2(FLO_type arg_a, FLO_type arg_b) {
        fp_number_type a;
        fp_number_type b;
        D_00234B78((FLO_union_type *)&arg_a, &a);
        D_00234B78((FLO_union_type *)&arg_b, &b);
        return D_00235328(&a, &b);
}





extern float __make_fp(fp_class_type, unsigned int, int, USItype);
