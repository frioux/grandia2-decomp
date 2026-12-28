/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

typedef u32 USItype;
typedef u64 UDItype;
typedef UDItype fractype;
typedef USItype halffractype;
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
static __inline__ int fp_isnan(fp_number_type *x) {
    return x->class == CLASS_SNAN || x->class == CLASS_QNAN;
}
static __inline__ int fp_isinf(fp_number_type *x) {
    return x->class == CLASS_INFINITY;
}
static __inline__ int fp_iszero(fp_number_type *x) {
    return x->class == CLASS_ZERO;
}
int __fpcmp_parts_d(fp_number_type *a, fp_number_type *b) {
    if (fp_isnan(a) || fp_isnan(b)) {
        return 1;
    }
    if (fp_isinf(a) && fp_isinf(b)) {
        return b->sign - a->sign;
    }
    if (fp_isinf(a)) {
        return a->sign ? -1 : 1;
    }
    if (fp_isinf(b)) {
        return b->sign ? 1 : -1;
    }
    if (fp_iszero(a) && fp_iszero(b)) {
        return 0;
    }
    if (fp_iszero(a)) {
        return b->sign ? 1 : -1;
    }
    if (fp_iszero(b)) {
        return a->sign ? -1 : 1;
    }
    if (a->sign != b->sign) {
        return a->sign ? -1 : 1;
    }
    if (a->normal_exp > b->normal_exp) {
        return a->sign ? -1 : 1;
    }
    if (a->normal_exp < b->normal_exp) {
        return a->sign ? 1 : -1;
    }
    if (a->fraction.ll > b->fraction.ll) {
        return a->sign ? -1 : 1;
    }
    if (a->fraction.ll < b->fraction.ll) {
        return a->sign ? 1 : -1;
    }
    return 0;
}
