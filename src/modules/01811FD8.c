#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01811FD8(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    u8 v10[0x30];
    s32 v40;
    s32 v44;
    s32 v48;
    s32 pad4C;
    u8 v50[0xe0];
    switch (M(s32, a0, 0x30)) {
    case 1:
        ArchiveReadAsync(3, 59, 0);
        M(s32, a0, 0x30)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, a0, 0x30)++;
        }
        break;
    case 3:
        v4 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        M(s32, a0, 0xac) = BtlChunkUnpackAlloc(((u8 *)&v4));
        M(s32, a0, 0xa8) = BtlChunkUnpackAlloc(((u8 *)&v4));
        *(s32 *)(M(s32, a0, 0xa8)) = ((*(s32 *)(M(s32, a0, 0xa8))) & 0xfffffff8);
        M(s32, a0, 0xb4) = *(s32 *)(M(s32, M(s32, a0, 0xa8), 0x4));
        M(s32, a0, 0xb0) = ModelVlistCopy(*(s32 *)(M(s32, M(s32, a0, 0xa8), 0x4)));
        *(s32 *)(M(s32, M(s32, a0, 0xa8), 0x4)) = M(s32, a0, 0xb0);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, a0, 0xac));
        M(s32, a0, 0x30)++;
        break;
    case 4:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1), 0, 0, 0);
        njSetTextureName((a0 + 184), ((u8 *)v10), 0, 0x40000000);
        M(s32, a0, 0xc4) = (a0 + 184);
        M(s32, a0, 0xc8) = 1;
        njLoadTexture((a0 + 196));
        M(s32, a0, 0x30)++;
        break;
    case 5:
        v48 = ((u8 *)v50);
        v44 = (a0 + 52);
        v40 = 0;
        while (v40 < 5) {
            njSetTextureInfo(v48, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v40 + 2)), 0, 0, 0);
            njSetTextureName(v44, v48, 0, 0x40000000);
            v40 = (v40 + 1);
            v44 = (v44 + 12);
            v48 = (v48 + 44);
        }
        M(s32, a0, 0x70) = (a0 + 52);
        M(s32, a0, 0x74) = 5;
        njLoadTexture((a0 + 112));
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, a0, 0x30) = 0;
        break;
    }
}
