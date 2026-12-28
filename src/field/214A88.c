#include "common.h"

extern s32 func_00214B88(f32 *, f32);
extern s32 func_00214D08(f32 *, f32);
extern s32 func_00214F70();

s32 func_00214A88(f32 *p, f32 t) {
    if (func_00214B88(p, t) == 0) {
        (*(void (**)(char *, s32, s32, s32, s32))0x103E40)(STR_00245120, p[0], p[1], p[2], t);
    } else {
        (*(void (**)(char *, s32, s32, s32, s32))0x103E40)(STR_00245140, p[0], p[1], p[2], t);
    }
    return 1;
}

s32 func_00214B48(f32 *p, f32 t) {
    return func_00214D08(p, t);
}

s32 func_00214B68(void) {
    return func_00214F70();
}

extern void func_002148A8(f32 *, f32 *);
extern f32 func_00214760(f32 *, f32 *);
extern f32 D_00249400;
extern f32 D_00249404;
extern f32 D_00249408;
extern f32 D_0024940C;
extern f32 D_00249410;
extern f32 D_00249414;

s32 func_00214B88(f32 *pos, f32 half) {
    f32 v[4];
    f32 corner[4];
    f32 z;
    f32 ax;
    f32 ay;

    v[0] = pos[0];
    v[1] = pos[1];
    v[2] = pos[2];
    v[3] = 1.0f;
    corner[0] = 0.57735f;
    corner[1] = 0.57735f;
    corner[2] = 0.57735f;
    corner[3] = 0.0f;
    func_002148A8(v, v);
    func_002148A8(corner, corner);
    z = v[2];
    ax = __builtin_fabsf(v[0]);
    ay = __builtin_fabsf(v[1]);
    half *= (*(f32 (**)(f32))0x101994)(func_00214760(corner, corner));
    if (z + half < 0.0f) {
        return 0;
    }
    if (D_00249404 * z + half * D_00249400 < ax) {
        return 0;
    }
    if (D_0024940C * z + half * D_00249408 < ay) {
        return 0;
    }
    if (D_00249410 < z - half) {
        return 0;
    }
    if (z + half < D_00249414) {
        return 0;
    }
    return 1;
}

s32 func_00214D08(f32 *pos, f32 half) {
    f32 v[4];
    f32 corner[4];
    f32 z;
    f32 ax;
    f32 ay;

    v[0] = pos[0];
    v[1] = pos[1];
    v[2] = pos[2];
    v[3] = 1.0f;
    corner[0] = 0.57735f;
    corner[1] = 0.57735f;
    corner[2] = 0.57735f;
    corner[3] = 0.0f;
    func_002148A8(v, v);
    func_002148A8(corner, corner);
    z = v[2];
    ax = __builtin_fabsf(v[0]);
    ay = __builtin_fabsf(v[1]);
    half *= (*(f32 (**)(f32))0x101994)(func_00214760(corner, corner));
    if (z + half < 0.0f) {
        return 0;
    }
    if (D_00249404 * z + half * D_00249400 < ax) {
        return 0;
    }
    if (D_0024940C * z + half * D_00249408 < ay) {
        return 0;
    }
    if (D_00249410 < z - half) {
        return 0;
    }
    if (z + half < D_00249414) {
        return 0;
    }
    return 1;
}
