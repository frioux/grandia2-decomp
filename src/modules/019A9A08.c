#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_019A9A08(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    u8 v10[0x30];
    s32 v40;
    s32 v44;
    s32 v48;
    s32 pad4C;
    u8 v50[0x30];
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x5c)) {
    case 1:
        v8 = memAlloc(0x40000);
        *(s32 *)v8 = 0;
        njSetTextureInfo(((u8 *)v10), v8, 0x902, 0x200, 128);
        M(s32, v4, 0x70) = 1;
        M(s32, v4, 0x6c) = (v4 + 96);
        njSetTextureName((v4 + 96), ((u8 *)v10), 0x110, 0x40800000);
        njLoadTexture((v4 + 108));
        njSetTextureInfo(((u8 *)v10), v8, 0x902, 0x200, 0x100);
        M(s32, v4, 0x84) = 1;
        M(s32, v4, 0x80) = (v4 + 116);
        njSetTextureName((v4 + 116), ((u8 *)v10), 0x111, 0x40800000);
        njLoadTexture((v4 + 128));
        memFree(v8);
        ArchiveReadAsync(6, 111, 0);
        M(s32, v4, 0x5c)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
            M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5);
            M(s32, v4, 0x10) = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6);
            M(s32, v4, 0x14) = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 7);
            M(s32, v4, 0x18) = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 8);
            M(s32, v4, 0x1c) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            M(s32, v4, 0x5c)++;
        }
        break;
    case 3:
        v48 = ((u8 *)v50);
        v44 = (v4 + 32);
        v40 = 0;
        while (v40 <= 0) {
            njSetTextureInfo(v48, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v40 + 9)), 0, 0, 0);
            njSetTextureName(v44, v48, 0, 0x40000000);
            v40 = (v40 + 1);
            v44 = (v44 + 12);
            v48 = (v48 + 44);
        }
        M(s32, v4, 0x2c) = (v4 + 32);
        M(s32, v4, 0x30) = 1;
        njLoadTexture((v4 + 44));
        M(s32, v4, 0x5c)++;
        break;
    case 4:
        if (BankLoadAsync(0xaf3, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 10))) {
            njReleaseTexture((v4 + 128));
            njReleaseTexture((v4 + 108));
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x5c) = 0;
        }
        break;
    }
}
