/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 220: only where the move of cy sits (before the divides here, in the
 * delay slot of the call on the disc) */
#include "common.h"

/* libvu0: vectors and matrices on vector unit 0 in macro mode. The two `.word`
 * instructions are `vsqrt`, which the assembler encodes differently. */

typedef f32 sceVu0FVECTOR[4];
typedef f32 sceVu0FMATRIX[4][4];
typedef s32 sceVu0IVECTOR[4];

extern s128 D_003F9620[];

extern void sceVu0UnitMatrix(sceVu0FMATRIX);
extern void sceVu0MulMatrix(sceVu0FMATRIX, sceVu0FMATRIX, sceVu0FMATRIX);

void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, f32 scrz, f32 ax, f32 ay, f32 cx, f32 cy,
                            f32 zmin, f32 zmax, f32 nearz, f32 farz) {
    f32 az, cz;
    sceVu0FMATRIX mt;

    az = farz * nearz * (-zmin + zmax) / (-nearz + farz);
    cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
    sceVu0UnitMatrix(m);
    m[0][0] = m[1][1] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = m[2][3] = 1.0f;
    sceVu0UnitMatrix(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[3][0] = cx;
    mt[3][1] = cy;
    mt[3][2] = cz;
    sceVu0MulMatrix(m, mt, m);
}
