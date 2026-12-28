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
static __inline__ int fp_isnan(fp_number_type *x) {
    return x->class == CLASS_SNAN || x->class == CLASS_QNAN;
}
static __inline__ int fp_isinf(fp_number_type *x) {
    return x->class == CLASS_INFINITY;
}
static __inline__ int fp_iszero(fp_number_type *x) {
    return x->class == CLASS_ZERO;
}
void __unpack_f(FLO_union_type *, fp_number_type *);
USItype fptoui(FLO_type arg_a) {
    fp_number_type a;

    __unpack_f((FLO_union_type *)&arg_a, &a);
    if (fp_iszero(&a))
        return 0;
    if (fp_isnan(&a))
        return 0;
    if (a.sign)
        return 0;
    if (fp_isinf(&a))
        return ((USItype)~0);
    if (a.normal_exp < 0)
        return 0;
    if (a.normal_exp > 31)
        return ((USItype)~0);
    else if (a.normal_exp > (23 + 7L))
        return a.fraction.ll << (a.normal_exp - (23 + 7L));
    else
        return a.fraction.ll >> ((23 + 7L) - a.normal_exp);
}
