#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_016C0868(s32 a0, s32 a1) {
    s32 v8;
    s32 padC;
    u8 v10[0x30];
    u8 v40[0x30];
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 40, 0);
        (*(s32 *)a1)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a1)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        M(s32, a1, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0x8)) = ((*(s32 *)(M(s32, a1, 0x8))) & 0xfffffff8);
        (*(s32 *)a1)++;
        break;
    case 4:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1), 0, 0, 0);
        njSetTextureName((a1 + 12), ((u8 *)v10), 0, 0x40000000);
        M(s32, a1, 0x18) = (a1 + 12);
        M(s32, a1, 0x1c) = 1;
        njLoadTexture((a1 + 24));
        (*(s32 *)a1)++;
        break;
    case 5:
        njSetTextureInfo(((u8 *)v40), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2), 0, 0, 0);
        njSetTextureName((a1 + 32), ((u8 *)v40), 0, 0x40000000);
        M(s32, a1, 0x2c) = (a1 + 32);
        M(s32, a1, 0x30) = 1;
        njLoadTexture((a1 + 44));
        (*(s32 *)a1)++;
        break;
    case 6:
        if (BankLoadAsync(0x780, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3))) {
            (*(s32 *)a1)++;
        }
        break;
    case 7:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        *(s32 *)a1 = 0;
        break;
    }
}
