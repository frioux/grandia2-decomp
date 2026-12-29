#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01001550(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    u8 v20[0xb0];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x180)) {
    case 1:
        ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 11), 0);
        M(s32, v4, 0x180)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(*(s32 *)v4) = ((*(s32 *)(*(s32 *)v4)) & 0xfffffff8);
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
            M(s32, v4, 0x4) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x8) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            M(s32, v4, 0x180)++;
        }
        break;
    case 3:
        v10 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
        M(s32, v4, 0x11c) = BtlChunkUnpackAlloc(((u8 *)&v10));
        M(s32, v4, 0x118) = BtlChunkUnpackAlloc(((u8 *)&v10));
        *(s32 *)(M(s32, v4, 0x118)) = ((*(s32 *)(M(s32, v4, 0x118))) & 0xfffffff8);
        v10 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5);
        M(s32, v4, 0x120) = BtlChunkUnpackAlloc(((u8 *)&v10));
        v10 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6);
        M(s32, v4, 0x124) = BtlChunkUnpackAlloc(((u8 *)&v10));
        v10 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 7);
        M(s32, v4, 0x128) = BtlChunkUnpackAlloc(((u8 *)&v10));
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x11c));
        M(s32, v4, 0x180)++;
        break;
    case 4:
        v1C = ((u8 *)v20);
        v18 = (v4 + 232);
        v14 = 0;
        while (v14 < 4) {
            njSetTextureInfo(v1C, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v14 + 8)), 0, 0, 0);
            njSetTextureName(v18, v1C, 0, 0x40000000);
            v14 = (v14 + 1);
            v18 = (v18 + 12);
            v1C = (v1C + 44);
        }
        M(s32, v4, 0xe0) = (v4 + 232);
        M(s32, v4, 0xe4) = 4;
        njLoadTexture((v4 + 224));
        M(s32, v4, 0x180)++;
        break;
    case 5:
        if (BankLoadAsync(0x349, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x180) = 0;
        }
        break;
    }
}
