/* Parked: score 1402. The disc keeps the addresses of the two globals in saved registers. */
#include "common.h"
#include "field_draw.h"

extern void * volatile D_0018C7D0;
extern void * volatile D_0018C7D8;
extern NJS_TEXANIM D_0018A3D8[8][16];
extern void *func_00185278(s32 size);

void func_001826E0(void) {
    s32 i;
    s32 j;
    s32 w;
    s32 h;

    D_0018C7D0 = func_00185278(0x20);
    D_0018C7D8 = func_00185278(0x74);
//P
    w = 16;
    h = 16;
//E
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 16; j++) {
            D_0018A3D8[i][j].sx = w;
            D_0018A3D8[i][j].sy = h;
            D_0018A3D8[i][j].cx = 0;
            D_0018A3D8[i][j].cy = 0;
            D_0018A3D8[i][j].u1 = j * w + 1;
            D_0018A3D8[i][j].v1 = i * h + 1;
            D_0018A3D8[i][j].u2 = j * w + 16;
            D_0018A3D8[i][j].v2 = i * h + 16;
            D_0018A3D8[i][j].texid = 4;
            D_0018A3D8[i][j].attr = 0;
        }
    }
}
