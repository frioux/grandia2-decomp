#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01760D20(s32 a0, s32 a1) {
    s32 pad8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x530];
    switch (M(s32, a1, 0x3e8)) {
    case 1:
        ArchiveReadAsync(3, 54, 0);
        M(s32, a1, 0x3e8)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, a1, 0x3e8)++;
        }
        break;
    case 3:
        if (BankLoadAsync(0x78a, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            M(s32, a1, 0x3e8)++;
        }
        break;
    case 4:
        v10 = a1;
        v14 = ((u8 *)v20);
        vC = 0;
        while (vC < 30) {
            njSetTextureInfo(v14, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (vC + 10)), 0, 0, 0);
            njSetTextureName(v10, v14, 0, 0x40000000);
            vC = (vC + 1);
            v10 = (v10 + 12);
            v14 = (v14 + 44);
        }
        M(s32, a1, 0x168) = a1;
        M(s32, a1, 0x16c) = 30;
        njLoadTexture((a1 + 0x168));
        M(s32, a1, 0x3e8)++;
        break;
    case 5:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, a1, 0x3e8) = 0;
        break;
    }
}
