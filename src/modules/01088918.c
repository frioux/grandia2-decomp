#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01088918(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    u8 v20[0x30];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0xf10)) {
    case 1:
        ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 13), 0);
        M(s32, v4, 0xf10)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
            M(s32, v4, 0x4) = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5);
            M(s32, v4, 0x20) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x24) = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(M(s32, v4, 0x24)) = ((*(s32 *)(M(s32, v4, 0x24))) & 0xfffffff8);
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6);
            M(s32, v4, 0x28) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x8) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x20));
            M(s32, v4, 0xf10)++;
        }
        break;
    case 3:
        v18 = ((u8 *)v20);
        v14 = (v4 + 20);
        v10 = 0;
        while (v10 <= 0) {
            njSetTextureInfo(v18, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v10 + 4)), 0, 0, 0);
            njSetTextureName(v14, v18, 0, 0x40000000);
            v10 = (v10 + 1);
            v14 = (v14 + 12);
            v18 = (v18 + 44);
        }
        M(s32, v4, 0xc) = (v4 + 20);
        M(s32, v4, 0x10) = 1;
        njLoadTexture((v4 + 12));
        M(s32, v4, 0xf10)++;
        break;
    case 4:
        if (BankLoadAsync(0x365, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0xf10) = 0;
        }
        break;
    }
}
