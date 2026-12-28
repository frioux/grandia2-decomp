/* score 670. */
#include "common.h"

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;
extern u8 *D_0023A3D4;
extern s32 *D_00238EE8;
extern s32 *mapBorderHitList;
extern s32 *D_00238EF0;
extern s32 D_00239E84;
extern s32 mapPolyHitFlags;
extern s32 D_00246E34;

s32 func_001DBCC0(Vec4 *, f32 *);
s32 func_001DBC90(Vec4 *, f32);
s32 func_001DBBD0(Vec4 *, Vec4 *, f32 *);
s32 func_001DCD40(Vec4 *, f32);
s32 func_001DC7C0(Vec4 *, f32);
s32 func_001DD1B0(Vec4 *, f32);
s32 func_001DD3D0(Vec4 *, Vec4 *, Vec4 *, f32, f32);
void *func_001DE358(Vec4 *, Vec4 *, f32);
s32 MapBorderSlide(Vec4 *, Vec4 *, f32);
void *func_001DE580(Vec4 *, Vec4 *, f32);
void *MapPolyResolve(Vec4 *, Vec4 *, f32);

void *func_001DD7A8(f32 *pos, f32 *move, f32 r) {
    Vec4 mid;
    Vec4 from;
    Vec4 to;
    Vec4 step;
    s32 count;
    s32 done;
    void *ground;
    void *v;
    f32 y;
    f32 reach;
    f32 *p;
    f32 sx;
    f32 sy;
    f32 sz;
    s32 unused[8];
    ground = 0;
    mapPolyHitFlags = 0;
    if (((__builtin_fabsf(pos[0]) > 18000.0f) || (__builtin_fabsf(pos[1]) > 18000.0f)) || (__builtin_fabsf(pos[2]) > 18000.0f)) {
        return 0;
    }
    func_001DBCC0(&from, pos);
    from.w = 0;
    func_001DBCC0(&mid, move);
    func_001DBC90(&mid, 0.5f);
    func_001DBBD0(&mid, &mid, pos);
    mid.w = 0;
    func_001DBCC0(&to, pos);
    func_001DBBD0(&to, &to, move);
    to.w = 1.0f;
    func_001DBCC0(&step, move);
    step.w = 0;
    p = move;
    sx = *(p++);
    sy = p[0];
    sz = p[1];
    reach = ((*((f32 (**)(f32)) 0x101994))(((sx * sx) + (sy * sy)) + (sz * sz)) * 0.5f) + r;
    D_00238EE8 = (s32 *) (D_0023A3D4 + 0x4000);
    mapBorderHitList = (s32 *) (D_0023A3D4 + 0x14000);
    D_00238EF0 = (s32 *) (D_0023A3D4 + 0x24000);
    *mapBorderHitList = 0;
    func_001DCD40(&mid, reach);
    *D_00238EE8 = 0;
    func_001DC7C0(&mid, reach);
    *D_00238EF0 = 0;
    func_001DD1B0(&mid, reach);
    mapPolyHitFlags = 0;
    if (D_00246E34 != 0) {
        func_001DD3D0(&mid, &from, &to, reach, r);
    }
    done = 0;
    count = 0;
    do {
    }
    while (0);
    if (D_00239E84 & 4) {
        count = func_001DE358(&step, &from, r) != 0;
    }
    if ((D_00239E84 & 2) && MapBorderSlide(&step, &from, r)) {
        count++;
    }
    if (D_00239E84 & 1) {
        v = func_001DE580(&step, &from, r);
        if (v != 0) {
            y = step.y;
            ground = v;
            done = 1;
            count++;
        }
        if (D_00239E84 & 1) {
            v = MapPolyResolve(&step, &from, r);
            if (v != 0) {
                if ((done == 1) && (step.y < y)) {
                    step.y = y;
                }
                ground = v;
            }
        }
    }
    if (D_00239E84 & 2) {
        MapBorderSlide(&step, &from, r);
    }
    if ((count >= 2) && ((*((f32 (**)(f32)) 0x101994))((move[0] * move[0]) + (move[2] * move[2])) < 1.0f)) {
        p = move;
        *(p++) = 0;
        p[0] = 0;
        p[1] = 0;
        return ground;
    }
    p = move;
    *(p++) = step.x;
    p[0] = step.y;
    p[1] = step.z;
    return ground;
}
