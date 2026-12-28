/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
/*
 * Derived from GCC's software floating point library (gcc/config/fp-bit.c),
 * Copyright (C) 1994, 1995, 1996, 1997, 1998 Free Software Foundation, Inc.
 * It is distributed under the GNU General Public License, version 2 or
 * later, with the exception that lets the compiled file be linked into
 * other programs without restriction. This file stays under that license;
 * see THIRD_PARTY.md.
 */
/* Software floating point, after GCC's fp-bit.c: the routines ee-gcc's
 * libgcc provides for double (and here also float) arithmetic. Each overlay
 * that needs them links its own copy, so this source is shared.
 *
 * Define FLOAT for the single precision set, else double precision. */
#include "common.h"

typedef unsigned int USItype;
typedef int SItype;
typedef unsigned long UDItype;

#ifdef FLOAT

typedef float FLO_type;
typedef USItype fractype;
typedef SItype intfrac;
#define NGARDS 7
#define GARDROUND 0x3f
#define GARDMASK 0x7f
#define GARDMSB 0x40
#define FRACBITS 23
#define EXPBITS 8
#define EXPBIAS 127
#define EXPMAX 0xff
#define FRAC_NBITS 32
#define FRACHIGH 0x80000000
#define QUIET_NAN 0x100000
#define pack __pack_f
#define unpack __unpack_f
#define fpadd_parts __fpadd_parts_f
#define fpcmp_parts __fpcmp_parts_f
#define ADD __addsf3
#define SUB __subsf3
#define MUL __mulsf3
#define DIV __divsf3
#define CMP __cmpsf2
#define SI_TO __floatsisf
#define TO_SI __fixsfsi
#define TO_USI __fixunssfsi
#define NEG __negsf2
#define MAKE __make_fp
#define CONVERT __extendsfdf2
#define thenan __thenan_sf

#else

typedef double FLO_type;
typedef UDItype fractype;
typedef long intfrac;
#define NGARDS 8L
#define GARDROUND 0x7f
#define GARDMASK 0xff
#define GARDMSB 0x80
#define FRACBITS 52
#define EXPBITS 11
#define EXPBIAS 1023
#define EXPMAX 0x7ff
#define FRAC_NBITS 64
#define FRACHIGH 0x8000000000000000L
#define QUIET_NAN 0x8000000000000L
#define pack __pack_d
#define unpack __unpack_d
#define fpadd_parts __fpadd_parts_d
#define fpcmp_parts __fpcmp_parts_d
#define ADD __adddf3
#define SUB __subdf3
#define MUL __muldf3
#define DIV __divdf3
#define CMP __cmpdf2
#define SI_TO __floatsidf
#define TO_SI __fixdfsi
#define TO_USI __fixunsdfsi
#define NEG __negdf2
#define MAKE __make_dp
#define CONVERT __truncdfsf2
#define thenan __thenan_df

#endif

#define IMPLICIT_1 ((fractype)1 << (FRACBITS + NGARDS))
#define IMPLICIT_2 ((fractype)1 << (FRACBITS + 1 + NGARDS))
#define NORMAL_EXPMIN (-(EXPBIAS) + 1)
#define MAX_SI_INT 0x7fffffff
#define MAX_USI_INT 0xffffffff
#define LSHIFT(a) { a = (a & 1) | (a >> 1); }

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
        fractype fraction:FRACBITS __attribute__((packed));
        unsigned int exp:EXPBITS __attribute__((packed));
        unsigned int sign:1 __attribute__((packed));
    } bits;
} FLO_union_type;

extern fp_number_type thenan;

FLO_type pack(fp_number_type *src);
void unpack(FLO_union_type *src, fp_number_type *dst);
int fpcmp_parts(fp_number_type *a, fp_number_type *b);

static inline int isnan(fp_number_type *x) {
    return x->class == CLASS_SNAN || x->class == CLASS_QNAN;
}

static inline int isinf(fp_number_type *x) {
    return x->class == CLASS_INFINITY;
}

static inline int iszero(fp_number_type *x) {
    return x->class == CLASS_ZERO;
}

static inline fp_number_type *nan(void) {
    return &thenan;
}
