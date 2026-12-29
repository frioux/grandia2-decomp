#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_013D3D68(s32 a0) {
    s32 pad4;
    s32 pad8;
    s32 padC;
    u8 v10[0x30];
    u8 v40[0x30];
    u8 v70[0x30];
    s32 vA0;
    s32 vA4;
    s32 vA8;
    vA0 = M(s32, a0, 0x118);
    vA4 = M(s32, a0, 0x120);
    switch (M(s32, vA0, 0x64)) {
    case 1:
        ArchiveReadAsync(5, ((((*(s32 *)vA4) - (*(s32 *)vA4 < 51 ? 1 : 21)) * 5) + 4), 0);
        M(s32, vA0, 0x64)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, vA0, 0x64)++;
        }
        break;
    case 3:
        vA8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        *(s32 *)vA0 = BtlChunkUnpackAlloc(((u8 *)&vA8));
        M(s32, vA0, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, vA0, 0x64)++;
        break;
    case 4:
        vA8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
        M(s32, vA0, 0xc) = BtlChunkUnpackAlloc(((u8 *)&vA8));
        vA8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6);
        M(s32, vA0, 0x8) = BtlChunkUnpackAlloc(((u8 *)&vA8));
        *(s32 *)(M(s32, vA0, 0x8)) = ((*(s32 *)(M(s32, vA0, 0x8))) & 0xfffffff8);
        M(s32, vA0, 0x64)++;
        break;
    case 5:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 7), 0, 0, 0);
        njSetTextureName((vA0 + 16), ((u8 *)v10), 0, 0x40000000);
        M(s32, vA0, 0x1c) = (vA0 + 16);
        M(s32, vA0, 0x20) = 1;
        njLoadTexture((vA0 + 28));
        M(s32, vA0, 0x64)++;
        break;
    case 6:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 8), 0, 0, 0);
        njSetTextureName((vA0 + 36), ((u8 *)v10), 0, 0x40000000);
        M(s32, vA0, 0x30) = (vA0 + 36);
        M(s32, vA0, 0x34) = 1;
        njLoadTexture((vA0 + 48));
        M(s32, vA0, 0x64)++;
    case 7:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 9), 0, 0, 0);
        njSetTextureName((vA0 + 56), ((u8 *)v10), 0, 0x40000000);
        njSetTextureInfo(((u8 *)v40), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 10), 0, 0, 0);
        njSetTextureName((vA0 + 68), ((u8 *)v40), 0, 0x40000000);
        njSetTextureInfo(((u8 *)v70), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 11), 0, 0, 0);
        njSetTextureName((vA0 + 80), ((u8 *)v70), 0, 0x40000000);
        M(s32, vA0, 0x5c) = (vA0 + 56);
        M(s32, vA0, 0x60) = 3;
        njLoadTexture((vA0 + 92));
        M(s32, vA0, 0x64)++;
        break;
    case 8:
        if (BankLoadAsync(0x7f4, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5))) {
            M(s32, vA0, 0x64)++;
        }
        break;
    case 9:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, vA0, 0x64) = 0;
        break;
    }
}
