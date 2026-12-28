#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01600068(s32 a0, s32 a1) {
    s32 pad8;
    s32 vC;
    u8 v10[0x30];
    u8 v40[0x30];
    u8 v70[0x420];
    switch (M(s32, a1, 0x150)) {
    case 1:
        ArchiveReadAsync(3, 28, 0);
        M(s32, a1, 0x150)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, a1, 0x150)++;
        }
        break;
    case 3:
        if (BankLoadAsync(0x7ed, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            M(s32, a1, 0x150)++;
        }
        break;
    case 4:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1), 0, 0, 0);
        njSetTextureName(a1, ((u8 *)v10), 0, 0x40000000);
        M(s32, a1, 0xc) = a1;
        M(s32, a1, 0x10) = 1;
        njLoadTexture((a1 + 12));
        M(s32, a1, 0x150)++;
        break;
    case 5:
        njSetTextureInfo(((u8 *)v40), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2), 0, 0, 0);
        njSetTextureName((a1 + 20), ((u8 *)v40), 0, 0x40000000);
        M(s32, a1, 0x20) = (a1 + 20);
        M(s32, a1, 0x24) = 1;
        njLoadTexture((a1 + 32));
        M(s32, a1, 0x150)++;
        break;
    case 6:
        vC = 0;
        while (vC < 24) {
            njSetTextureInfo((((u8 *)v70) + (vC * 44)), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (vC + 3)), 0, 0, 0);
            njSetTextureName((s32)((u8 *)&((struct { u8 pad[40]; struct { u8 b[12]; } e[1]; } *)a1)->e[vC]), (((u8 *)v70) + (vC * 44)), 0, 0x40000000);
            vC = (vC + 1);
        }
        M(s32, a1, 0x148) = (a1 + 40);
        M(s32, a1, 0x14c) = 24;
        njLoadTexture((a1 + 0x148));
        M(s32, a1, 0x150)++;
        break;
    case 7:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, a1, 0x150) = 0;
        break;
    }
}
