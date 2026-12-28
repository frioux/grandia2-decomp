#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];
extern s32 func_01641C50(s32);

void func_01640470(s32 a0, s32 a1) {
    s32 v8;
    s32 padC;
    u8 v10[0x30];
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 32, 0);
        (*(s32 *)a1)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a1)++;
        }
        break;
    case 3:
        v8 = *(s32 *)((*(s32 *)(*(s32 *)btlReadBufferPtr)) + 8);
        if (v8 == 96) {
            njMemCopy32((a1 + 24), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0), (v8 / 32));
        } else {
            func_01641C50((a1 + 24));
        }
        (*(s32 *)a1)++;
        break;
    case 4:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1), 0, 0, 0);
        njSetTextureName((a1 + 4), ((u8 *)v10), 0, 0x40000000);
        M(s32, a1, 0x10) = (a1 + 4);
        M(s32, a1, 0x14) = 1;
        njLoadTexture((a1 + 16));
        (*(s32 *)a1)++;
        break;
    case 5:
        if (BankLoadAsync(0x7f1, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2))) {
            (*(s32 *)a1)++;
        }
        break;
    case 6:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        *(s32 *)a1 = 0;
        break;
    }
}
