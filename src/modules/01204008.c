#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01204008(s32 a0) {
    s32 pad4;
    s32 pad8;
    s32 padC;
    u8 v10[0x30];
    s32 v40;
    s32 v44;
    s32 v48;
    v40 = M(s32, a0, 0x118);
    v44 = M(s32, a0, 0x120);
    switch (M(s32, v40, 0x3c)) {
    case 1:
        ArchiveReadAsync(5, ((((*(s32 *)v44) - (*(s32 *)v44 < 51 ? 1 : 21)) * 5) + 4), 0);
        M(s32, v40, 0x3c)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, v40, 0x3c)++;
        }
        break;
    case 3:
        v48 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        *(s32 *)v40 = BtlChunkUnpackAlloc(((u8 *)&v48));
        M(s32, v40, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, v40, 0x3c)++;
        break;
    case 4:
        v48 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
        M(s32, v40, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v48));
        v48 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6);
        M(s32, v40, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v48));
        *(s32 *)(M(s32, v40, 0x8)) = ((*(s32 *)(M(s32, v40, 0x8))) & 0xfffffff8);
        v48 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 7);
        M(s32, v40, 0x10) = BtlChunkUnpackAlloc(((u8 *)&v48));
        *(s32 *)(M(s32, v40, 0x10)) = ((*(s32 *)(M(s32, v40, 0x10))) & 0xfffffff8);
        M(s32, v40, 0x3c)++;
        break;
    case 5:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 8), 0, 0, 0);
        njSetTextureName((v40 + 20), ((u8 *)v10), 0, 0x40000000);
        M(s32, v40, 0x20) = (v40 + 20);
        M(s32, v40, 0x24) = 1;
        njLoadTexture((v40 + 32));
        M(s32, v40, 0x3c)++;
        break;
    case 6:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 9), 0, 0, 0);
        njSetTextureName((v40 + 40), ((u8 *)v10), 0, 0x40000000);
        M(s32, v40, 0x34) = (v40 + 40);
        M(s32, v40, 0x38) = 1;
        njLoadTexture((v40 + 52));
        M(s32, v40, 0x3c)++;
        break;
    case 7:
        if (BankLoadAsync(0x7f4, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5))) {
            M(s32, v40, 0x3c)++;
        }
        break;
    case 8:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, v40, 0x3c) = 0;
        break;
    }
}
