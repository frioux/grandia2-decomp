#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_019F9EF8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x30];
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x398)) {
    case 1:
        ArchiveReadAsync(6, 152, 0);
        M(s32, v4, 0x398)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0xc)) = ((*(s32 *)(M(s32, v4, 0xc))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
            M(s32, v4, 0x10) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x10)) = ((*(s32 *)(M(s32, v4, 0x10))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5);
            M(s32, v4, 0x14) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x18) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x18)) = ((*(s32 *)(M(s32, v4, 0x18))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6);
            M(s32, v4, 0x1c) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x1c)) = ((*(s32 *)(M(s32, v4, 0x1c))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 7);
            M(s32, v4, 0x20) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x24) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x24)) = ((*(s32 *)(M(s32, v4, 0x24))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 8);
            M(s32, v4, 0x28) = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 9);
            M(s32, v4, 0x2c) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x2c)) = ((*(s32 *)(M(s32, v4, 0x2c))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 10);
            M(s32, v4, 0x30) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            M(s32, v4, 0x398)++;
        }
        break;
    case 3:
        v14 = ((u8 *)v20);
        v10 = (v4 + 52);
        vC = 0;
        while (vC <= 0) {
            njSetTextureInfo(v14, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (vC + 11)), 0, 0, 0);
            njSetTextureName(v10, v14, 0, 0x40000000);
            vC = (vC + 1);
            v10 = (v10 + 12);
            v14 = (v14 + 44);
        }
        M(s32, v4, 0x40) = (v4 + 52);
        M(s32, v4, 0x44) = 1;
        njLoadTexture((v4 + 64));
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x8));
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x14));
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x20));
        M(s32, v4, 0x398)++;
        break;
    case 4:
        if (BankLoadAsync(0xb13, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 12))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x398) = 0;
        }
        break;
    }
}
