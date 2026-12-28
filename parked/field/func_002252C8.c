#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    s32 color;
} S2252C8Vert;

typedef struct {
    s8 active;
    u8 pad1[7];
} S23B188;

typedef struct {
    u8 pad0[0xC];
    f32 x;
    f32 y;
    f32 z;
} S23B184;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S249738;

extern s32 D_0023B1A0;
extern S23B188 *D_0023B188;
extern S23B184 *D_0023B184;
extern S249738 D_249738[4];
extern void func_002249A0(void);

void func_002252C8(void) {
    S2252C8Vert v[4];
    s32 drawn = 0;
    s32 i = 0;

    func_002249A0();
    (*(void (**)(s32))0x100A28)(0x1000);
    v[0].color = 0x7FFFFFFF;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].color = 0x7FFFFFFF;
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[2].color = 0x7FFFFFFF;
    v[2].u = 1.0f;
    v[2].v = 0.0f;
    v[3].color = 0x7FFFFFFF;
    v[3].u = 1.0f;
    v[3].v = 1.0f;
    for (; i < D_0023B1A0; i++) {
        if (D_0023B188[i].active != 0) {
            v[0].x = D_0023B184[i].x + D_249738[0].x;
            v[0].y = D_0023B184[i].y + D_249738[0].y;
            v[0].z = D_0023B184[i].z + D_249738[0].z;
            v[1].x = D_0023B184[i].x + D_249738[1].x;
            v[1].y = D_0023B184[i].y + D_249738[1].y;
            v[1].z = D_0023B184[i].z + D_249738[1].z;
            v[2].x = D_0023B184[i].x + D_249738[2].x;
            v[2].y = D_0023B184[i].y + D_249738[2].y;
            v[2].z = D_0023B184[i].z + D_249738[2].z;
            v[3].x = D_0023B184[i].x + D_249738[3].x;
            v[3].y = D_0023B184[i].y + D_249738[3].y;
            v[3].z = D_0023B184[i].z + D_249738[3].z;
            drawn++;
            (*(void (**)(S2252C8Vert *, s32, s32))0x100620)(v, 4, 0);
            if (drawn >= 0x11) {
                break;
            }
        }
    }
}
