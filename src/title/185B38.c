#include "common.h"
#include "slots.h"

void func_00185B38(f32 *arg0) {
    f32 *var_a0;
    f32 *var_v0;
    f32 temp_f0;
    s32 var_v1;

    var_a0 = arg0;
    var_v1 = 0xF;
    var_v0 = **(f32 ***)0x10200C;
    do {
        temp_f0 = *var_a0;
        var_v1 -= 1;
        var_a0 += 1;
        *var_v0 = temp_f0;
        var_v0 += 1;
    } while (var_v1 >= 0);
}

/* Transforms a point by the current matrix into its translation row (VU0). */
void func_00185B70(f32 *in) {
    f32 v[4];
    f32 *m = **(f32 ***)0x10200C;

    v[0] = in[0];
    v[1] = in[1];
    v[2] = in[2];
    v[3] = 0.0f;
    asm volatile("lqc2 $vf1, 0x0(%0)\n\t"
                 "lqc2 $vf4, 0x0(%1)\n\t"
                 "lqc2 $vf5, 0x10(%1)\n\t"
                 "lqc2 $vf6, 0x20(%1)\n\t"
                 "lqc2 $vf7, 0x30(%1)\n\t"
                 "vmulax.xyzw ACC, $vf4, $vf1x\n\t"
                 "vmadday.xyzw ACC, $vf5, $vf1y\n\t"
                 "vmaddaz.xyzw ACC, $vf6, $vf1z\n\t"
                 "vmaddw.xyzw $vf2, $vf7, $vf0w\n\t"
                 "sqc2 $vf2, 0x30(%1)" : : "r"(v), "r"(m) : "memory");
}


/* Transforms a point by the current matrix into its translation row (VU0). */


void func_00185BD0(s32 x, s32 y, s32 z) {
    f32 m[16];
    f32 unused[16];
    f32 c1 = njSin(x);
    f32 s1 = njCos(x);
    f32 c2 = njSin(y);
    f32 s2 = njCos(y);
    f32 c3 = njSin(z);
    f32 s3 = njCos(z);

    m[0] = s2 * s3;
    m[1] = s2 * c3;
    m[2] = -c2;
    m[3] = 0.0f;
    m[4] = -(s1 * c3) + c1 * c2 * s3;
    m[5] = s1 * s3 + c1 * c2 * c3;
    m[6] = c1 * s2;
    m[7] = 0.0f;
    m[8] = c1 * c3 + s1 * c2 * s3;
    m[9] = -(c1 * s3) + s1 * c2 * c3;
    m[10] = s1 * s2;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
    njMultiMatrix(0, m);
}
