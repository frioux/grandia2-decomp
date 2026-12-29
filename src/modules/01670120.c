#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01670120(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x30];
    switch (M(s32, a0, 0x14)) {
    case 1:
        ArchiveReadAsync(3, 35, 0);
        M(s32, a0, 0x14)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, a0, 0x14)++;
        }
        break;
    case 3:
        v4 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        *(s32 *)a0 = BtlChunkUnpackAlloc(((u8 *)&v4));
        M(s32, a0, 0x4) = BtlChunkUnpackAlloc(((u8 *)&v4));
        *(s32 *)(M(s32, a0, 0x4)) = ((*(s32 *)(M(s32, a0, 0x4))) & 0xfffffff8);
        *(s32 *)(M(s32, M(s32, a0, 0x4), 0x2c)) = ((*(s32 *)(M(s32, M(s32, a0, 0x4), 0x2c))) & 0xfffffff8);
        v4 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, a0, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v4));
        *(s32 *)(M(s32, a0, 0x8)) = ((*(s32 *)(M(s32, a0, 0x8))) & 0xfffffff8);
        *(s32 *)(M(s32, M(s32, a0, 0x8), 0x2c)) = ((*(s32 *)(M(s32, M(s32, a0, 0x8), 0x2c))) & 0xfffffff8);
        v4 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
        M(s32, a0, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v4));
        *(s32 *)(M(s32, a0, 0xc)) = ((*(s32 *)(M(s32, a0, 0xc))) & 0xfffffff8);
        *(s32 *)(M(s32, M(s32, a0, 0xc), 0x2c)) = ((*(s32 *)(M(s32, M(s32, a0, 0xc), 0x2c))) & 0xfffffff8);
        v4 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
        M(s32, a0, 0x10) = BtlChunkUnpackAlloc(((u8 *)&v4));
        *(s32 *)(M(s32, a0, 0x10)) = ((*(s32 *)(M(s32, a0, 0x10))) & 0xfffffff8);
        v8 = M(s32, M(s32, a0, 0x10), 0x2c);
        while (v8) {
            *(s32 *)v8 = ((*(s32 *)v8) & 0xfffffff8);
            v8 = M(s32, v8, 0x30);
        }
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), *(s32 *)a0);
        M(s32, a0, 0x14)++;
        break;
    case 4:
        v10 = ((u8 *)v20);
        vC = (a0 + 36);
        v8 = 0;
        while (v8 <= 0) {
            njSetTextureInfo(v10, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v8 + 4)), 0, 0, 0);
            njSetTextureName(vC, v10, 0, 0x40000000);
            v8 = (v8 + 1);
            vC = (vC + 12);
            v10 = (v10 + 44);
        }
        M(s32, a0, 0x30) = (a0 + 36);
        M(s32, a0, 0x34) = 1;
        njLoadTexture((a0 + 48));
        M(s32, a0, 0x14)++;
        break;
    case 5:
        if (BankLoadAsync(0x7f4, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, a0, 0x14) = 0;
        }
        break;
    }
}
