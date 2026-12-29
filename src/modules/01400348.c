#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01400348(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    u8 v10[0x2c0];
    s32 v2D0;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x8)) {
    case 1:
        ArchiveReadAsync(5, ((((*(s32 *)v8) - (*(s32 *)v8 < 51 ? 1 : 21)) * 5) + 3), 0);
        M(s32, v4, 0x8)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, v4, 0x8)++;
        }
        break;
    case 3:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, v4, 0x8)++;
        break;
    case 4:
        if (BankLoadAsync(0x7e9, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5))) {
            M(s32, v4, 0x8)++;
        }
        break;
    case 5:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
        M(s32, v4, 0xd8) = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0xd4) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0xd4)) = ((*(s32 *)(M(s32, v4, 0xd4))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0xd8));
        M(s32, v4, 0x8)++;
        break;
    case 6:
        v2D0 = 0;
        while (v2D0 < 16) {
            njSetTextureInfo((((u8 *)v10) + (v2D0 * 44)), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v2D0 + 10)), 0, 0, 0);
            njSetTextureName((s32)((u8 *)&((struct { u8 pad[12]; struct { u8 b[12]; } e[1]; } *)v4)->e[v2D0]), (((u8 *)v10) + (v2D0 * 44)), 0, 0x40000000);
            v2D0 = (v2D0 + 1);
        }
        M(s32, v4, 0xcc) = (v4 + 12);
        M(s32, v4, 0xd0) = 16;
        njLoadTexture((v4 + 204));
        M(s32, v4, 0x8)++;
        break;
    case 7:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, v4, 0x8) = 0;
        break;
    }
}
