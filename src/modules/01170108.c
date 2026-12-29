#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01170108(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    u8 v20[0x30];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x24)) {
    case 1:
        ArchiveReadAsync(5, ((((*(s32 *)v8) - (*(s32 *)v8 < 51 ? 1 : 21)) * 5) + 2), 0);
        M(s32, v4, 0x24)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            M(s32, v4, 0x1c) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x20) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            M(s32, v4, 0x24)++;
        }
        break;
    case 3:
        v10[0] = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
        M(s32, v4, 0x4) = BtlChunkUnpackAlloc(((u8 *)v10));
        *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)v10));
        *(s32 *)(*(s32 *)v4) = ((*(s32 *)(*(s32 *)v4)) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x4));
        M(s32, v4, 0x24)++;
    case 4:
        njSetTextureInfo(((u8 *)v20), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4), 0, 0, 0);
        njSetTextureName((v4 + 8), ((u8 *)v20), 0, 0x40000000);
        M(s32, v4, 0x14) = (v4 + 8);
        M(s32, v4, 0x18) = 1;
        njLoadTexture((v4 + 20));
        M(s32, v4, 0x24)++;
        break;
    case 5:
        if (BankLoadAsync(0x7ee, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x24) = 0;
        }
        break;
    }
}
