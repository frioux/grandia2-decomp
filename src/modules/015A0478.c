#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_015A0478(s32 a0, s32 a1) {
    s32 v8;
    s32 padC;
    u8 v10[0x30];
    u8 v40[0x30];
    s32 v70;
    s32 v74;
    switch (M(s32, a1, 0x1c)) {
    case 1:
        v8 = memAlloc(0x80000);
        *(s32 *)v8 = 0;
        njSetTextureInfo(((u8 *)v10), v8, 0x902, 0x200, 0x200);
        M(s32, a1, 0x18) = 1;
        M(s32, a1, 0x14) = (a1 + 8);
        njSetTextureName((a1 + 8), ((u8 *)v10), 0x110, 0x40800000);
        njLoadTexture((a1 + 20));
        memFree(v8);
        ArchiveReadAsync(3, 22, 0);
        M(s32, a1, 0x1c)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, a1, 0x1c)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        *(s32 *)a1 = BtlChunkUnpackAlloc(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, a1, 0x4) = BtlChunkUnpackAlloc(((u8 *)&v8));
        M(s32, a1, 0x1c)++;
        break;
    case 4:
        v70 = (a1 + 48);
        v74 = (a1 + 60);
        njSetTextureInfo(((u8 *)v40), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2), 0, 0, 0);
        njSetTextureName(v70, ((u8 *)v40), 0, 0x40000000);
        *(s32 *)v74 = v70;
        M(s32, v74, 0x4) = 1;
        njLoadTexture(v74);
        M(s32, a1, 0x1c)++;
        break;
    case 5:
        if (BankLoadAsync(0x7e7, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3))) {
            M(s32, a1, 0x1c)++;
        }
        break;
    case 6:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        njReleaseTexture((a1 + 20));
        M(s32, a1, 0x1c) = 0;
        break;
    }
}
