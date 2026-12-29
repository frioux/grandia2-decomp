#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_019FFDC0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x90];
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x264)) {
    case 1:
        ArchiveReadAsync(6, 157, 0);
        M(s32, v4, 0x264)++;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            M(s32, v4, 0x264)++;
        }
        break;
    case 3:
        v14 = ((u8 *)v20);
        v10 = (v4 + 16);
        vC = 0;
        while (vC < 3) {
            njSetTextureInfo(v14, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (vC + 3)), 0, 0, 0);
            njSetTextureName(v10, v14, 0, 0x40000000);
            vC = (vC + 1);
            v10 = (v10 + 12);
            v14 = (v14 + 44);
        }
        M(s32, v4, 0x8) = (v4 + 16);
        M(s32, v4, 0xc) = 3;
        njLoadTexture((v4 + 8));
        M(s32, v4, 0x264)++;
        break;
    case 4:
        if (BankLoadAsync(0xaf1, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x264) = 0;
        }
        break;
    }
}
