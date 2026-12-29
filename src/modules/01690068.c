#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01690068(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    u8 v10[0x30];
    s32 v40;
    s32 v44;
    s32 pad48;
    s32 pad4C;
    u8 v50[0x420];
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 37, 0);
        (*(s32 *)a1)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a1)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
        M(s32, a1, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0xc)) = ((*(s32 *)(M(s32, a1, 0xc))) & 0xfffffff8);
        (*(s32 *)a1)++;
        break;
    case 4:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4), 0, 0, 0);
        njSetTextureName((a1 + 16), ((u8 *)v10), 0, 0x40000000);
        M(s32, a1, 0x1c) = (a1 + 16);
        M(s32, a1, 0x20) = 1;
        njLoadTexture((a1 + 28));
        (*(s32 *)a1)++;
        break;
    case 5:
        v40 = (a1 + 36);
        v44 = ((u8 *)v50);
        vC = 0;
        while (vC < 24) {
            njSetTextureInfo(v44, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (vC + 10)), 0, 0, 0);
            njSetTextureName(v40, v44, 0, 0x40000000);
            vC = (vC + 1);
            v40 = (v40 + 12);
            v44 = (v44 + 44);
        }
        M(s32, a1, 0x144) = (a1 + 36);
        M(s32, a1, 0x148) = 24;
        njLoadTexture((a1 + 0x144));
        (*(s32 *)a1)++;
        break;
    case 6:
        if (BankLoadAsync(0x7f6, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2))) {
            (*(s32 *)a1)++;
        }
        break;
    case 7:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        *(s32 *)a1 = 0;
        break;
    }
}
