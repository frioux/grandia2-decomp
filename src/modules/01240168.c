#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01240168(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    u8 v10[0x30];
    u8 v40[0x30];
    u8 v70[0x30];
    u8 vA0[0x420];
    s32 v4C0;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x16c)) {
    case 1:
        ArchiveReadAsync(5, ((((*(s32 *)v8) - (*(s32 *)v8 < 51 ? 1 : 21)) * 5) + 3), 0);
        M(s32, v4, 0x16c)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, v4, 0x16c)++;
        }
        break;
    case 3:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, v4, 0x16c)++;
        M(s32, v4, 0x16c)++;
        break;
    case 4:
        M(s32, v4, 0x16c)++;
        break;
    case 5:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4), 0, 0, 0);
        njSetTextureName((v4 + 8), ((u8 *)v10), 0, 0x40000000);
        M(s32, v4, 0x14) = (v4 + 8);
        M(s32, v4, 0x18) = 1;
        njLoadTexture((v4 + 20));
        M(s32, v4, 0x16c)++;
        break;
    case 6:
        njSetTextureInfo(((u8 *)v40), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5), 0, 0, 0);
        njSetTextureName((v4 + 28), ((u8 *)v40), 0, 0x40000000);
        M(s32, v4, 0x28) = (v4 + 28);
        M(s32, v4, 0x2c) = 1;
        njLoadTexture((v4 + 40));
        M(s32, v4, 0x16c)++;
        break;
    case 7:
        njSetTextureInfo(((u8 *)v70), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6), 0, 0, 0);
        njSetTextureName((v4 + 48), ((u8 *)v70), 0, 0x40000000);
        M(s32, v4, 0x3c) = (v4 + 48);
        M(s32, v4, 0x40) = 1;
        njLoadTexture((v4 + 60));
        M(s32, v4, 0x16c)++;
        break;
    case 8:
        v4C0 = 0;
        while (v4C0 < 24) {
            njSetTextureInfo((((u8 *)vA0) + (v4C0 * 44)), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v4C0 + 10)), 0, 0, 0);
            njSetTextureName((s32)((u8 *)&((struct { u8 pad[68]; struct { u8 b[12]; } e[1]; } *)v4)->e[v4C0]), (((u8 *)vA0) + (v4C0 * 44)), 0, 0x40000000);
            v4C0 = (v4C0 + 1);
        }
        M(s32, v4, 0x164) = (v4 + 68);
        M(s32, v4, 0x168) = 24;
        njLoadTexture((v4 + 0x164));
        M(s32, v4, 0x16c)++;
        break;
    case 9:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, v4, 0x16c) = 0;
        break;
    }
}
