/* score 429: two constants and two saved colour parts swap registers. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 pad[2];
} Corner;
extern u64 D_00820F80[];
extern s32 D_002E717C;
extern f32 D_002E7180;
extern s32 D_002E7184;
extern s32 D_002E7188;
extern f32 D_002E6B08[];
extern s32 func_00265C50(f32);
extern void func_002610E8(void *, s32);

void func_0026A400(void) {
    u32 color = (D_002E717C & 0xFFFFFF) | (((s32) (D_002E7180 * 128.0f)) << 24);
    u32 r = color & 0xFF;
    u32 b = (color >> 16) & 0xFF;
    u32 g = (color >> 8) & 0xFF;
    u32 a = color >> 24;
    Corner corner[4];
    u32 *rgba;
    s32 *xyz;
    s32 i;
    D_00820F80[0] = 0x1000000000000003UL;
    D_00820F80[1] = 0xE;
    D_00820F80[3] = 0x1A;
    D_00820F80[2] = 1;
    D_00820F80[5] = 0x47;
    D_00820F80[7] = 0x42;
    D_00820F80[6] = 0x44;
    D_00820F80[8] = 0x2026400000008004UL;
    D_00820F80[9] = 0x51;
    D_00820F80[4] = 0;
    corner[0].x = 0.0f;
    corner[0].y = 0.0f;
    corner[1].x = 0.0f;
    corner[1].y = 480.0f;
    corner[2].x = 640.0f;
    corner[2].y = 0.0f;
    corner[3].x = 640.0f;
    corner[3].y = 480.0f;
    rgba = (u32 *) (D_00820F80 + 10);
    xyz = (s32 *) (D_00820F80 + 12);
    for (i = 0; i < 4; i++) {
        rgba[0] = b;
        rgba[1] = g;
        rgba[2] = r;
        rgba[3] = a;
        xyz[0] = func_00265C50(corner[i].x + ((f32)D_002E7184 + 2048.0f - 640.0f + D_002E6B08[3]));
        xyz[1] = func_00265C50(corner[i].y + ((f32)D_002E7188 + 2048.0f - 480.0f + D_002E6B08[4]));
        xyz[2] = 0;
        xyz[3] = 1;
        rgba += 8;
        xyz += 8;
    }
    func_002610E8(D_00820F80, 13);
}
