/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef f32 sceVu0FVECTOR[4];
typedef f32 sceVu0FMATRIX[4][4];
typedef s32 sceVu0IVECTOR[4];
extern s128 sceVpu0ResetPacket[];
extern void sceVu0UnitMatrix();
extern void sceVu0MulMatrix(sceVu0FMATRIX, sceVu0FMATRIX, sceVu0FMATRIX);

void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, f32 scrz, f32 ax, f32 ay, f32 cx, f32 cy, f32 zmin, f32 zmax, f32 nearz, f32 farz) {
    f32 az;
    f32 cz;
    sceVu0FMATRIX mt;
    cz = (((-zmax) * nearz) + (zmin * farz)) / ((-nearz) + farz);
    az = ((farz * nearz) * ((-zmin) + zmax)) / ((-nearz) + farz);
    sceVu0UnitMatrix(m, m);
    m[0][0] = (m[1][1] = scrz);
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = (m[2][3] = 1.0f);
    sceVu0UnitMatrix(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[3][0] = cx;
    mt[3][1] = cy;
    mt[3][2] = cz;
    sceVu0MulMatrix(m, mt, m);
}
