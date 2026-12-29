#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_011C1970(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    u8 v20[0x420];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (*(s32 *)v4) {
    case 1:
        ArchiveReadAsync(5, ((((*(s32 *)v8) - (*(s32 *)v8 < 51 ? 1 : 21)) * 5) + 2), 0);
        (*(s32 *)v4)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)v4)++;
        }
        break;
    case 3:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        M(s32, v4, 0x4) = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0x8) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        (*(s32 *)v4)++;
        break;
    case 4:
        if (BankLoadAsync(0x78c, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3))) {
            (*(s32 *)v4)++;
        }
        break;
    case 5:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
        M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0x10) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0x10)) = ((*(s32 *)(M(s32, v4, 0x10))) & 0xfffffff8);
        *(s32 *)(M(s32, v4, 0x10)) = ((*(s32 *)(M(s32, v4, 0x10))) | 32);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0xc));
        (*(s32 *)v4)++;
        break;
    case 6:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5);
        M(s32, v4, 0x14) = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0x18) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0x18)) = ((*(s32 *)(M(s32, v4, 0x18))) & 0xfffffff8);
        *(s32 *)(M(s32, v4, 0x18)) = ((*(s32 *)(M(s32, v4, 0x18))) | 32);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x14));
        (*(s32 *)v4)++;
        break;
    case 7:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6);
        M(s32, v4, 0x1c) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0x1c)) = ((*(s32 *)(M(s32, v4, 0x1c))) & 0xfffffff8);
        (*(s32 *)v4)++;
        break;
    case 8:
        v18 = ((u8 *)v20);
        v14 = (v4 + 32);
        v10 = 0;
        while (v10 < 24) {
            njSetTextureInfo(v18, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v10 + 10)), 0, 0, 0);
            njSetTextureName(v14, v18, 0, 0x40000000);
            v10 = (v10 + 1);
            v14 = (v14 + 12);
            v18 = (v18 + 44);
        }
        M(s32, v4, 0x140) = (v4 + 32);
        M(s32, v4, 0x144) = 24;
        njLoadTexture((v4 + 0x140));
        (*(s32 *)v4)++;
        break;
    case 9:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        *(s32 *)v4 = 0;
        break;
    }
}
