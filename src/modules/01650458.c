#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];
extern s32 func_016537E0(s32);

void func_01650458(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    u8 v10[0x30];
    u8 v40[0x30];
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 33, 0);
        (*(s32 *)a1)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a1)++;
        }
        break;
    case 3:
        v8 = *(s32 *)((*(s32 *)(*(s32 *)btlReadBufferPtr)) + 8);
        if (v8 == 160) {
            njMemCopy32((a1 + 48), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0), (v8 / 32));
        } else {
            func_016537E0((a1 + 48));
        }
        (*(s32 *)a1)++;
        break;
    case 4:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        BattleFree(BtlChunkUnpackAlloc(((u8 *)&v8)));
        M(s32, a1, 0x4) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0x4)) = ((*(s32 *)(M(s32, a1, 0x4))) & 0xfffffff8);
        vC = M(s32, M(s32, a1, 0x4), 0x2c);
        *(s32 *)vC = ((*(s32 *)vC) & 0xfffffff8);
        vC = M(s32, vC, 0x30);
        *(s32 *)vC = ((*(s32 *)vC) & 0xfffffff8);
        (*(s32 *)a1)++;
        break;
    case 5:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2), 0, 0, 0);
        njSetTextureName((a1 + 8), ((u8 *)v10), 0, 0x40000000);
        M(s32, a1, 0x14) = (a1 + 8);
        M(s32, a1, 0x18) = 1;
        njLoadTexture((a1 + 20));
        (*(s32 *)a1)++;
        break;
    case 6:
        njSetTextureInfo(((u8 *)v40), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3), 0, 0, 0);
        njSetTextureName((a1 + 28), ((u8 *)v40), 0, 0x40000000);
        M(s32, a1, 0x28) = (a1 + 28);
        M(s32, a1, 0x2c) = 1;
        njLoadTexture((a1 + 40));
        (*(s32 *)a1)++;
        break;
    case 7:
        if (BankLoadAsync(0x7f2, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4))) {
            (*(s32 *)a1)++;
        }
        break;
    case 8:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        *(s32 *)a1 = 0;
        break;
    }
}
