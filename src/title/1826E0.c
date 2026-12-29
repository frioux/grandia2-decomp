#include "common.h"
#include "field_draw.h"

extern void *D_0018C7D0;
extern void *D_0018C7D8;
extern NJS_TEXANIM D_0018A3D8[];
extern void *func_00185278(s32 size);

void func_001826E0(void) {
    s32 i;
    s32 j;
    void *block;
    s32 w;
    s32 h;
    w = 16;
    h = 16;
    D_0018C7D0 = block = func_00185278(0x20);
    D_0018C7D8 = block = func_00185278(0x74);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 16; j++) {
            D_0018A3D8[i * 16 + j].sx = w;
            D_0018A3D8[i * 16 + j].sy = h;
            D_0018A3D8[i * 16 + j].cx = 0;
            D_0018A3D8[i * 16 + j].cy = 0;
            D_0018A3D8[i * 16 + j].u1 = (j * w) + 1;
            D_0018A3D8[i * 16 + j].v1 = (h * i) + 1;
            D_0018A3D8[i * 16 + j].u2 = (j * w) + 16;
            D_0018A3D8[i * 16 + j].v2 = (i * h) + 16;
            D_0018A3D8[i * 16 + j].texid = 4;
            D_0018A3D8[i * 16 + j].attr = 0;
        }
    }
}
