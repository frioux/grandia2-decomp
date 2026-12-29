#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01022F28(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    u8 v20[0x90];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x998)) {
    case 1:
        ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 11), 0);
        M(s32, v4, 0x998)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
            M(s32, v4, 0x998)++;
        }
        break;
    case 3:
        v18 = ((u8 *)v20);
        v14 = (v4 + 16);
        v10 = 0;
        while (v10 < 3) {
            njSetTextureInfo(v18, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v10 + 3)), 0, 0, 0);
            njSetTextureName(v14, v18, 0, 0x40000000);
            v10 = (v10 + 1);
            v14 = (v14 + 12);
            v18 = (v18 + 44);
        }
        M(s32, v4, 0x8) = (v4 + 16);
        M(s32, v4, 0xc) = 3;
        njLoadTexture((v4 + 8));
        M(s32, v4, 0x998)++;
        break;
    case 4:
        if (BankLoadAsync(0x34d, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x998) = 0;
        }
        break;
    }
}
