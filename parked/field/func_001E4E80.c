/* score 1960. The frame is 32 bytes short; the count of points is bumped earlier on the disc. */
#include "common.h"

extern f32 *D_00246F18[3];
extern f32 *D_00246F2C;

void func_001E5AB0(s32, f32 *, s32, f32 *);
void func_001E58C0(s32, f32 **, s32, f32 **, s32);
f32 func_001E5448(s32, f32 *, s32, f32 *, s32);

#define SQRT(x) (*(f32 (**)(f32))0x101994)(x)

static inline double dabs(double x) {
    if (x < 0.0) {
        x = 0.0 - x;
    }
    return x;
}

/* Puts points at even distances along the splines through a path's points,
 * whose spacing the path's fourth list asks for. */
s32 func_001E4E80(f32 **in, f32 **out, s32 n) {
    f32 v[3];
    f32 sum;
    f32 pos;
    s32 i;
    s32 j;
    s32 k;
    s32 nm1;
    s32 seg;
    s32 step;
    s32 cnt;
    s32 w;
    s32 o;

    sum = 0.0f;
    for (i = 0; i < n; i++) {
        sum += in[3][i];
    }
    nm1 = n - 1;
    seg = sum / n;
    if (seg == 0) {
        seg++;
    }
    step = 0;
    for (j = 0; j < nm1; j++) {
        v[0] = in[0][j + 1] - in[0][j];
        v[1] = in[1][j + 1] - in[1][j];
        v[2] = in[2][j + 1] - in[2][j];
        v[0] = SQRT(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        if (step < v[0]) {
            step = v[0];
        }
    }
    step = step * 10 / seg;
    if (step == 0) {
        step = seg * 10;
    }
    for (i = 0; i < 3; i++) {
        func_001E5AB0(step, in[i], n, D_00246F18[i]);
    }
    func_001E58C0(step, in, n, D_00246F18, 0);
    o = 0;
    for (i = 0; i < nm1; i++) {
        pos = 0.0f;
        w = 0;
        v[0] = 0.0f;
        for (j = 0; j < step; j++) {
            v[0] += D_00246F2C[i * step + j];
        }
        cnt = v[0] / in[3][i];
        if (o + 3 > 0x660) {
            return o;
        }
        for (k = 0; k < 3; k++) {
            out[k][o / 3] = in[k][i];
            o++;
        }
        for (j = 1; j < cnt; j++) {
            if (o + 3 > 0x660) {
                return o;
            }
            if (w < step) {
                do {
                    f32 *len = &D_00246F2C[i * step + w];
                    f32 target = j * (v[0] / cnt);
                    double a = dabs((double)target - dabs(pos));
                    double b = dabs(pos + *len - target);

                    if (a < b) {
                        break;
                    }
                    pos += *len;
                    w++;
                } while (w < step);
            }
            for (k = 0; k < 3; k++) {
                out[k][o / 3] = func_001E5448(step, in[k], n, D_00246F18[k], i * step + w);
                o++;
            }
        }
    }
    if (o + 3 > 0x660) {
        return o;
    }
    for (k = 0; k < 3; k++) {
        out[k][o / 3] = in[k][i];
        o++;
    }
    return o;
}
