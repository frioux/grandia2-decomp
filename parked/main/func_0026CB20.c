/* score 380: the order of some divisions and two sums. */
#include "common.h"

typedef f32 Matrix[4][4];

extern f32 D_002E7118[2];
void func_0025D860(Matrix);
void func_0025A3E0(Matrix, Matrix);

/* the view-screen matrix and the two matrices used for clipping */
void func_0026CB20(Matrix screen, Matrix clip, Matrix window, f32 scrz, f32 ax, f32 ay, f32 cx, f32 cy,
                   f32 zmin, f32 zmax, f32 nearz, f32 farz) {
    Matrix mt;
    f32 az;
    f32 cz;
    f32 gx;
    f32 gy;

    az = farz * nearz * (-zmin + zmax) / (-nearz + farz);
    cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
    func_0025D860(screen);
    screen[1][1] = screen[0][0] = scrz;
    screen[2][2] = 0.0f;
    screen[3][3] = 0.0f;
    screen[2][3] = screen[3][2] = 1.0f;
    func_0025D860(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[0][3] = cx;
    mt[1][3] = cy;
    mt[2][3] = cz;
    func_0025A3E0(screen, mt);
    gx = nearz * D_002E7118[0] / scrz;
    gy = nearz * D_002E7118[1] / scrz;
    func_0025D860(clip);
    clip[3][3] = 0.0f;
    clip[3][2] = 1.0f;
    clip[2][2] = (farz + nearz) / (farz - nearz);
    clip[2][3] = farz * nearz * -2.0f / (farz - nearz);
    clip[1][1] = (nearz + nearz) / (gy + gy);
    clip[0][0] = (nearz + nearz) / (gx + gx);
    func_0025D860(window);
    window[0][3] = cx;
    window[1][3] = cy;
    window[3][3] = 1.0f;
    window[0][0] = scrz * ax * gx / nearz;
    window[1][1] = scrz * ay * gy / nearz;
    window[2][2] = (-zmax + zmin) * 0.5f;
    window[2][3] = (zmax + zmin) * 0.5f;
}
