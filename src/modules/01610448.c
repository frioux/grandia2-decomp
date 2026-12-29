#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01610448(s32 a0, s32 a1) {
    s32 v8;
    s32 padC;
    u8 v10[0x30];
    u8 v40[0x30];
    s32 v70;
    s32 v74;
    switch (M(s32, a1, 0x38)) {
    case 1:
        v8 = memAlloc(0x40000);
        *(s32 *)v8 = 0;
        njSetTextureInfo(((u8 *)v10), v8, 0x902, 0x200, 128);
        M(s32, a1, 0x10) = 1;
        M(s32, a1, 0xc) = a1;
        njSetTextureName(a1, ((u8 *)v10), 0x110, 0x40800000);
        njLoadTexture((a1 + 12));
        njSetTextureInfo(((u8 *)v10), v8, 0x902, 0x200, 0x100);
        M(s32, a1, 0x24) = 1;
        M(s32, a1, 0x20) = (a1 + 20);
        njSetTextureName((a1 + 20), ((u8 *)v10), 0x111, 0x40800000);
        njLoadTexture((a1 + 32));
        memFree(v8);
        ArchiveReadAsync(3, 29, 0);
        M(s32, a1, 0x38)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, a1, 0x38)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        M(s32, a1, 0x28) = BtlChunkUnpackAlloc(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, a1, 0x2c) = BtlChunkUnpackAlloc(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
        M(s32, a1, 0x30) = BtlChunkUnpackAlloc(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
        M(s32, a1, 0x34) = BtlChunkUnpackAlloc(((u8 *)&v8));
        M(s32, a1, 0x38)++;
        break;
    case 4:
        if (BankLoadAsync(0x7ee, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4))) {
            M(s32, a1, 0x38)++;
        }
        break;
    case 5:
        v70 = (a1 + 80);
        v74 = (a1 + 92);
        njSetTextureInfo(((u8 *)v40), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5), 0, 0, 0);
        njSetTextureName(v70, ((u8 *)v40), 0, 0x40000000);
        *(s32 *)v74 = v70;
        M(s32, v74, 0x4) = 1;
        njLoadTexture(v74);
        M(s32, a1, 0x38)++;
        break;
    case 6:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        njReleaseTexture((a1 + 32));
        njReleaseTexture((a1 + 12));
        M(s32, a1, 0x38) = 0;
        break;
    }
}
