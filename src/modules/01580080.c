#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];
extern s32 func_01582AF8(s32);

void func_01580080(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    u8 v10[0x30];
    s32 v40;
    s32 v44;
    s32 pad48;
    s32 pad4C;
    u8 v50[0x840];
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 20, 0);
        (*(s32 *)a1)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a1)++;
        }
        break;
    case 3:
        v8 = *(s32 *)((*(s32 *)(*(s32 *)btlReadBufferPtr)) + 8);
        if (v8 == 200) {
            njMemCopy32((a1 + 4), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0), (v8 / 32));
        } else {
            func_01582AF8((a1 + 4));
        }
        (*(s32 *)a1)++;
        break;
    case 4:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, a1, 0xcc) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0xcc)) = ((*(s32 *)(M(s32, a1, 0xcc))) & 0xfffffff8);
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
        M(s32, a1, 0xd0) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0xd0)) = ((*(s32 *)(M(s32, a1, 0xd0))) & 0xfffffff8);
        *(s32 *)(M(s32, a1, 0xd0)) = ((*(s32 *)(M(s32, a1, 0xd0))) | 16);
        *(s32 *)(M(s32, M(s32, a1, 0xd0), 0x2c)) = ((*(s32 *)(M(s32, M(s32, a1, 0xd0), 0x2c))) & 0xfffffff8);
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
        M(s32, a1, 0xd4) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0xd4)) = ((*(s32 *)(M(s32, a1, 0xd4))) & 0xfffffff8);
        (*(s32 *)a1)++;
        break;
    case 5:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4), 0, 0, 0);
        njSetTextureName((a1 + 216), ((u8 *)v10), 0, 0x40000000);
        M(s32, a1, 0xe4) = (a1 + 216);
        M(s32, a1, 0xe8) = 1;
        njLoadTexture((a1 + 228));
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5), 0, 0, 0);
        njSetTextureName((a1 + 236), ((u8 *)v10), 0, 0x40000000);
        M(s32, a1, 0xf8) = (a1 + 236);
        M(s32, a1, 0xfc) = 1;
        njLoadTexture((a1 + 248));
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6), 0, 0, 0);
        njSetTextureName((a1 + 0x100), ((u8 *)v10), 0, 0x40000000);
        M(s32, a1, 0x10c) = (a1 + 0x100);
        M(s32, a1, 0x110) = 1;
        njLoadTexture((a1 + 0x10c));
        (*(s32 *)a1)++;
        break;
    case 6:
        v40 = (a1 + 0x114);
        v44 = ((u8 *)v50);
        vC = 0;
        while (vC < 48) {
            njSetTextureInfo(v44, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (vC + 10)), 0, 0, 0);
            njSetTextureName(v40, v44, 0, 0x40000000);
            vC = (vC + 1);
            v40 = (v40 + 12);
            v44 = (v44 + 44);
        }
        M(s32, a1, 0x354) = (a1 + 0x114);
        M(s32, a1, 0x358) = 48;
        njLoadTexture((a1 + 0x354));
        (*(s32 *)a1)++;
    case 7:
        if (BankLoadAsync(0x7e5, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 7))) {
            (*(s32 *)a1)++;
        }
        break;
    case 8:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        *(s32 *)a1 = 0;
        break;
    }
}
