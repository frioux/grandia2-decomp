#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01877D70(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    u8 v20[0x580];
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x15e8)) {
    case 1:
        ArchiveReadAsync(6, 13, 0);
        M(s32, v4, 0x15e8)++;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            M(s32, v4, 0x15e8)++;
        }
        break;
    case 3:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
        M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0xc)) = ((*(s32 *)(M(s32, v4, 0xc))) & 0xfffffff8);
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
        M(s32, v4, 0x10) = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0x14) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0x14)) = ((*(s32 *)(M(s32, v4, 0x14))) & 0xfffffff8);
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5);
        M(s32, v4, 0x18) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0x18)) = ((*(s32 *)(M(s32, v4, 0x18))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x8));
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x10));
        M(s32, v4, 0x15e8)++;
        break;
    case 4:
        v18 = ((u8 *)v20);
        v14 = (v4 + 28);
        v10 = 0;
        while (v10 < 32) {
            njSetTextureInfo(v18, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v10 + 6)), 0, 0, 0);
            njSetTextureName(v14, v18, 0, 0x40000000);
            v10 = (v10 + 1);
            v14 = (v14 + 12);
            v18 = (v18 + 44);
        }
        M(s32, v4, 0x19c) = (v4 + 28);
        M(s32, v4, 0x1a0) = 32;
        njLoadTexture((v4 + 0x19c));
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, v4, 0x15e8) = 0;
        break;
    }
}
