#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_0193A6C8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    u8 v20[0x60];
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x20fc)) {
    case 1:
        ArchiveReadAsync(6, 70, 0);
        M(s32, v4, 0x20fc)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0xc)) = ((*(s32 *)(M(s32, v4, 0xc))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
            M(s32, v4, 0x10) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x14) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x14)) = ((*(s32 *)(M(s32, v4, 0x14))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 14);
            M(s32, v4, 0x3c) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x40) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x40)) = ((*(s32 *)(M(s32, v4, 0x40))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 15);
            M(s32, v4, 0x44) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x44)) = ((*(s32 *)(M(s32, v4, 0x44))) & 0xfffffff8);
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x8));
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x10));
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x3c));
            M(s32, v4, 0x20fc)++;
        }
        break;
    case 3:
        v10 = 1;
        while (v10 < 10) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v10 + 4));
            ((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v10].a) = ((*(s32 *)(((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v10].a)) & 0xfffffff8);
            v10 = (v10 + 1);
        }
        M(s32, v4, 0x20fc)++;
        break;
    case 4:
        v18 = ((u8 *)v20);
        v14 = (v4 + 80);
        v10 = 0;
        while (v10 < 2) {
            njSetTextureInfo(v18, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v10 + 16)), 0, 0, 0);
            njSetTextureName(v14, v18, 0, 0x40000000);
            v10 = (v10 + 1);
            v14 = (v14 + 12);
            v18 = (v18 + 44);
        }
        M(s32, v4, 0x48) = (v4 + 80);
        M(s32, v4, 0x4c) = 2;
        njLoadTexture((v4 + 72));
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, v4, 0x20fc) = 0;
        break;
    }
}
