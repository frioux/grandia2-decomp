#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01780068(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x60];
    v4 = M(s32, a0, 0x14);
    switch (M(s32, v4, 0x20c)) {
    case 1:
        ArchiveReadAsync(3, 56, 0);
        M(s32, v4, 0x20c)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x4) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x4)) = ((*(s32 *)(M(s32, v4, 0x4))) & 0xfffffff8);
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), *(s32 *)v4);
            M(s32, v4, 0x20c)++;
        }
        break;
    case 3:
        v14 = ((u8 *)v20);
        v10 = (v4 + 8);
        vC = 0;
        while (vC < 2) {
            njSetTextureInfo(v14, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (vC + 1)), 0, 0, 0);
            njSetTextureName(v10, v14, 0, 0x40000000);
            vC = (vC + 1);
            v10 = (v10 + 12);
            v14 = (v14 + 44);
        }
        M(s32, v4, 0x20) = (v4 + 8);
        M(s32, v4, 0x24) = 2;
        njLoadTexture((v4 + 32));
        M(s32, v4, 0x20c)++;
        break;
    case 4:
        if (BankLoadAsync(0x78c, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x20c) = 0;
        }
        break;
    }
}
