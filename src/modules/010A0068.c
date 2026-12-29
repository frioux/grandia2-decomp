#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlWorkBufferPtr[];

void func_010A0068(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x30];
    v4 = M(s32, a0, 0x24) = BattleAlloc(20);
    if (!(ArchiveRead(5, ((((*(s32 *)a0) - (*(s32 *)a0 < 51 ? 1 : 21)) * 5) + 4), *(s32 *)(*(s32 *)btlWorkBufferPtr)))) return;
    v10 = ((u8 *)v20);
    vC = v4;
    v8 = 0;
    while (v8 <= 0) {
        njSetTextureInfo(v10, PackEntry(*(s32 *)(*(s32 *)btlWorkBufferPtr), v8), 0, 0, 0);
        njSetTextureName(vC, v10, 0, 0x40000000);
        v8 = (v8 + 1);
        vC = (vC + 12);
        v10 = (v10 + 44);
    }
    M(s32, v4, 0xc) = v4;
    M(s32, v4, 0x10) = 1;
    njLoadTexture((v4 + 12));
}
