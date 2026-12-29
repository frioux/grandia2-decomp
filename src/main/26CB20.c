#include "common.h"
#pragma cc 991111-01

typedef f32 Matrix[4][4];

extern f32 thClipHalfSize[2];
void njUnitMatrix(Matrix);
void njMultiMatrix(Matrix, Matrix);

/* the view-screen matrix and the two matrices used for clipping */
void thMakeViewMatrices(Matrix screen, Matrix clip, Matrix window, f32 scrz, f32 ax, f32 ay, f32 cx, f32 cy,
                   f32 zmin, f32 zmax, f32 nearz, f32 farz) {
    Matrix mt;
    f32 az;
    f32 cz;
    f32 gx;
    f32 gy;

    az = farz * nearz * (-zmin + zmax) / (-nearz + farz);
    cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
    njUnitMatrix(screen);
    screen[1][1] = screen[0][0] = scrz;
    screen[2][2] = 0.0f;
    screen[3][3] = 0.0f;
    screen[2][3] = screen[3][2] = 1.0f;
    njUnitMatrix(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[0][3] = cx;
    mt[1][3] = cy;
    mt[2][3] = cz;
    njMultiMatrix(screen, mt);
    gx = nearz * thClipHalfSize[0] / scrz;
    gy = nearz * thClipHalfSize[1] / scrz;
    njUnitMatrix(clip);
    clip[3][3] = 0.0f;
    clip[3][2] = 1.0f;
    clip[2][2] = (farz + nearz) / (farz - nearz);
    clip[2][3] = farz * nearz * -2.0f / (farz - nearz);
    clip[1][1] = (nearz + nearz) / (gy + gy);
    clip[0][0] = (nearz + nearz) / (gx + gx);
    njUnitMatrix(window);
    window[0][3] = cx;
    window[1][3] = cy;
    window[3][3] = 1.0f;
    window[0][0] = scrz * ax * gx / nearz;
    window[1][1] = scrz * ay * gy / nearz;
    window[2][2] = (-zmax + zmin) * 0.5f;
    window[2][3] = (zmax + zmin) * 0.5f;
}
