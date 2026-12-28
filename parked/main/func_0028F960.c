#include "common.h"
/* score 160: a view-screen matrix; a float parameter copy and two pairs of stores are ordered differently. */

typedef f32 Matrix[4][4];
void func_0028F478();
void func_0028F188(Matrix, Matrix, Matrix);

void func_0028F960(Matrix m, f32 scrz, f32 ax, f32 ay, f32 cx, f32 cy, f32 zmin, f32 zmax, f32 nearz, f32 farz) {
    f32 az;
    f32 cz;
    Matrix mt;
    cz = (((-zmax) * nearz) + (zmin * farz)) / ((-nearz) + farz);
    az = ((farz * nearz) * ((-zmin) + zmax)) / ((-nearz) + farz);
    func_0028F478(m, m);
    m[1][1] = (m[0][0] = scrz);
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[2][3] = (m[3][2] = 1.0f);
    func_0028F478(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[3][0] = cx;
    mt[3][1] = cy;
    mt[3][2] = cz;
    func_0028F188(m, mt, m);
}
