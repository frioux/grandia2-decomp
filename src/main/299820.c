/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

typedef u32 USItype;
typedef f32 SFtype;
typedef SFtype FLO_type;
typedef USItype fractype;
typedef u16 halffractype;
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
        halffractype l[2];
    } fraction;
} fp_number_type;
typedef union {
    FLO_type value;
    fractype value_raw;
    struct {
        fractype fraction : 23 __attribute__((packed));
        unsigned int exp : 8 __attribute__((packed));
        unsigned int sign : 1 __attribute__((packed));
    } bits;
} FLO_union_type;
void __unpack_f(FLO_union_type *, fp_number_type *);
fp_number_type *_fpadd_parts_f(fp_number_type *, fp_number_type *, fp_number_type *);
FLO_type __pack_f(fp_number_type *);
FLO_type fpsub(FLO_type arg_a, FLO_type arg_b) {
    fp_number_type a;
    fp_number_type b;
    fp_number_type tmp;
    fp_number_type *res;

    __unpack_f((FLO_union_type *)&arg_a, &a);
    __unpack_f((FLO_union_type *)&arg_b, &b);

    b.sign ^= 1;

    res = _fpadd_parts_f(&a, &b, &tmp);

    return __pack_f(res);
}
