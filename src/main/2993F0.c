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
FLO_type __pack_f(fp_number_type *src) {
    FLO_union_type dst;
    fractype fraction = src->fraction.ll;
    int sign = src->sign;
    int exp = 0;

    if (fp_isnan(src)) {
        exp = (0xff);
        if (src->class == CLASS_QNAN || 1) {
            fraction |= 0x100000L;
        }
    } else if (fp_isinf(src)) {
        exp = (0xff);
        fraction = 0;
    } else if (fp_iszero(src)) {
        exp = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exp = 0;
    } else {
        if (src->normal_exp < (-(127) + 1)) {
            int shift = (-(127) + 1) - src->normal_exp;

            exp = 0;

            if (shift > 32 - 7L) {
                fraction = 0;
            } else {
                fraction >>= shift;
            }
            fraction >>= 7L;
        } else if (src->normal_exp > 127) {
            exp = (0xff);
            fraction = 0;
        } else {
            exp = src->normal_exp + 127;
            if ((fraction & 0x7f) == 0x40) {
                if (fraction & (1 << 7L))
                    fraction += 0x3f + 1;
            } else {
                fraction += 0x3f;
            }
            if (fraction >= (1L << (23 + 1 + 7L))) {
                fraction >>= 1;
                exp += 1;
            }
            fraction >>= 7L;
        }
    }

    dst.bits.fraction = fraction;
    dst.bits.exp = exp;
    dst.bits.sign = sign;
    return dst.value;
}
