#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01570070(s32 a0, s32 a1) {
    s32 v8;
    s32 padC;
    u8 v10[0x30];
    s32 v40;
    s32 v44;
    s32 v48;
    s32 pad4C;
    u8 v50[0x30];
    switch (M(s32, a1, 0x64)) {
    case 1:
        v8 = memAlloc(0x40000);
        *(s32 *)v8 = 0;
        njSetTextureInfo(((u8 *)v10), v8, 0x902, 0x200, 128);
        M(s32, a1, 0x34) = 1;
        M(s32, a1, 0x30) = (a1 + 36);
        njSetTextureName((a1 + 36), ((u8 *)v10), 0x110, 0x40800000);
        njLoadTexture((a1 + 48));
        njSetTextureInfo(((u8 *)v10), v8, 0x902, 0x200, 0x100);
        M(s32, a1, 0x48) = 1;
        M(s32, a1, 0x44) = (a1 + 56);
        njSetTextureName((a1 + 56), ((u8 *)v10), 0x111, 0x40800000);
        njLoadTexture((a1 + 68));
        memFree(v8);
        ArchiveReadAsync(3, 19, 0);
        M(s32, a1, 0x64)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, a1, 0x64)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        *(s32 *)a1 = BtlChunkUnpackAlloc(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, a1, 0x4) = BtlChunkUnpackAlloc(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
        M(s32, a1, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
        M(s32, a1, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
        M(s32, a1, 0x64)++;
        break;
    case 4:
        v48 = ((u8 *)v50);
        v44 = (a1 + 16);
        v40 = 0;
        while (v40 <= 0) {
            njSetTextureInfo(v48, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v40 + 4)), 0, 0, 0);
            njSetTextureName(v44, v48, 0, 0x40000000);
            v40 = (v40 + 1);
            v44 = (v44 + 12);
            v48 = (v48 + 44);
        }
        M(s32, a1, 0x1c) = (a1 + 16);
        M(s32, a1, 0x20) = 1;
        njLoadTexture((a1 + 28));
        M(s32, a1, 0x64)++;
        break;
    case 5:
        if (BankLoadAsync(0x7e4, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, a1, 0x64) = 0;
            njReleaseTexture((a1 + 68));
            njReleaseTexture((a1 + 48));
        }
        break;
    }
}
