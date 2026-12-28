#include "common.h"

typedef struct {
    s32 class;
    u32 sign;
    s32 normal_exp;
    u64 fraction;
} fp_number_type;
typedef union {
    double value;
    u64 value_raw;
} FLO_union_type;
void func_00298828(FLO_union_type *, fp_number_type *);
fp_number_type *func_002988C8(fp_number_type *, fp_number_type *, fp_number_type *);
double func_002986F8(fp_number_type *);
double func_00298B60(double arg_a, double arg_b) {
    fp_number_type a;
    fp_number_type b;
    fp_number_type tmp;
    fp_number_type *res;
    FLO_union_type au, bu;

    au.value = arg_a;
    bu.value = arg_b;
    func_00298828(&au, &a);
    func_00298828(&bu, &b);
    b.sign ^= 1;
    res = func_002988C8(&a, &b, &tmp);
    return func_002986F8(res);
}
