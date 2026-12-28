/* score 1035. The float registers are numbered differently. */
#include "common.h"

extern s32 D_00246E34;

f32 func_00214870(f32);
void func_00232C68(f32 *, u32, f32);

/* Keeps a circle of radius r moving by v from pos out of another circle. */
s32 func_001DF588(f32 *c, f32 *v, f32 *pos, f32 radius, f32 r) {
    f32 ox, oz, x, z, d, sum, gap, vx, vz, vy, s, k, tx, tz;

    ox = pos[0];
    oz = pos[2];
    x = v[0] + ox;
    z = v[2] + oz;
    ox -= c[0];
    x -= c[0];
    z -= c[2];
    oz -= c[2];
    d = (*(f32 (**)(f32))0x101994)(x * x + z * z);
    if (d < 0.001f) {
        v[0] = 0.0f;
        v[2] = 0.0f;
        return 1;
    }
    sum = radius + r;
    k = gap = sum - d;
    if (k < 0.0f) {
        return 0;
    }
    vx = v[0];
    vz = v[2];
    if (vx * ox + vz * oz > 0.0f) {
        return 0;
    }
    vy = v[1];
    if (x * vx + z * vz < 0.0f) {
        k = d;
        k = gap / k;
        v[1] = vy + 0.0f;
        z *= k;
        x *= k;
        v[2] = vz + z;
        v[0] = vx + x;
    } else {
        tx = vx;
        vx = -vz;
        vz = tx;
        s = vz * vz + vx * vx;
        if (s < 0.001f) {
            v[0] = 0.0f;
            v[2] = 0.0f;
            return 1;
        }
        s = func_00214870(s);
        k = (x * vx + z * vz) * s;
        if (k > 0.0f) {
            s = s * (sum - k);
        } else {
            s = -s * (sum + k);
        }
        vz *= s;
        vx *= s;
        v[0] += vx;
        v[2] += vz;
    }
    if (D_00246E34 != 0) {
        func_00232C68(c, 0xFFC0C000, r);
    }
    return 1;
}
