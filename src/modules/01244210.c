#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01244210(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    u8 v10[0x30];
    u8 v40[0x420];
    s32 v460;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x144)) {
    case 1:
        ArchiveReadAsync(5, ((((*(s32 *)v8) - (*(s32 *)v8 < 51 ? 1 : 21)) * 5) + 4), 0);
        M(s32, v4, 0x144)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, v4, 0x144)++;
        }
        break;
    case 3:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, v4, 0x144)++;
        M(s32, v4, 0x144)++;
        break;
    case 4:
        M(s32, v4, 0x144)++;
        break;
    case 5:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4), 0, 0, 0);
        njSetTextureName((v4 + 8), ((u8 *)v10), 0, 0x40000000);
        M(s32, v4, 0x14) = (v4 + 8);
        M(s32, v4, 0x18) = 1;
        njLoadTexture((v4 + 20));
        M(s32, v4, 0x144)++;
        break;
    case 6:
        v460 = 0;
        while (v460 < 24) {
            njSetTextureInfo((((u8 *)v40) + (v460 * 44)), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v460 + 10)), 0, 0, 0);
            njSetTextureName((s32)((u8 *)&((struct { u8 pad[28]; struct { u8 b[12]; } e[1]; } *)v4)->e[v460]), (((u8 *)v40) + (v460 * 44)), 0, 0x40000000);
            v460 = (v460 + 1);
        }
        M(s32, v4, 0x13c) = (v4 + 28);
        M(s32, v4, 0x140) = 24;
        njLoadTexture((v4 + 0x13c));
        M(s32, v4, 0x144)++;
        break;
    case 7:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, v4, 0x144) = 0;
        break;
    }
}
