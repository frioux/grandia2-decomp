/* score 110: one extra nop at the top of the inner loop */
#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_016B2F98(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    v4 = M(s32, a0, 0x14);
    njSetTexture((v4 + 20));
    njSetTextureNum(0);
    njDrawTexture3DH((v4 + 0x10b8), 4, 1);
    v10 = 0;
    while (v10 < 2) {
        switch (v10) {
        case 0:
            v8 = (v4 + 248);
            vC = (v4 + 0x8d8);
            break;
        case 1:
            v8 = (v4 + 0x8d8);
            vC = (v4 + 0x10b8);
            break;
        }
        loop:
            if (M(s32, v8, 0x70)) {
                njSetTexture((s32)((u8 *)&((struct { u8 pad[100]; struct { u8 b[8]; } e[1]; } *)v4)->e[M(s32, v8, 0x84)]));
                njSetTextureNum(0);
                njDrawTexture3DH(v8, 4, 1);
            }
            v8 = (v8 + 168);
            if (!((u32)v8 < vC)) goto done;
            goto loop;
            done:
        v10 = (v10 + 1);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v20[0] = v20[1] = v20[2] = v20[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v20));
    DrawViewSet(0);
}
