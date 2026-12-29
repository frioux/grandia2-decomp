#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_015500B8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x60];
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 17, 0);
        (*(s32 *)a1)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a1)++;
        }
        break;
    case 3:
        v10 = ((u8 *)v20);
        vC = (a1 + 0x304);
        v8 = 0;
        while (v8 < 2) {
            njSetTextureInfo(v10, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v8 + 1)), 0, 0, 0);
            njSetTextureName(vC, v10, 0, 0x40000000);
            v8 = (v8 + 1);
            vC = (vC + 12);
            v10 = (v10 + 44);
        }
        M(s32, a1, 0x31c) = (a1 + 0x304);
        M(s32, a1, 0x320) = 2;
        njLoadTexture((a1 + 0x31c));
        (*(s32 *)a1)++;
        break;
    case 4:
        if (BankLoadAsync(0x7e2, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            *(s32 *)a1 = 0;
        }
        break;
    }
}
