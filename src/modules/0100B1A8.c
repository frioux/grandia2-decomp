#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_0100B1A8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    u8 v20[0x90];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x213c)) {
    case 1:
        ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 13), 0);
        M(s32, v4, 0x213c)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(M(s32, v4, 0xc)) = ((*(s32 *)(M(s32, v4, 0xc))) & 0xfffffff8);
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
            M(s32, v4, 0x10) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x14) = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(M(s32, v4, 0x14)) = ((*(s32 *)(M(s32, v4, 0x14))) & 0xfffffff8);
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 14);
            M(s32, v4, 0x3c) = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(M(s32, v4, 0x3c)) = ((*(s32 *)(M(s32, v4, 0x3c))) & 0xfffffff8);
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x8));
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x10));
            M(s32, v4, 0x213c)++;
        }
        break;
    case 3:
        v10[1] = 1;
        while (v10[1] < 10) {
            v10[0] = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v10[1] + 4));
            ((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v10[1]].a = BtlChunkUnpackAlloc(((u8 *)v10));
            *(s32 *)(((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v10[1]].a) = ((*(s32 *)(((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v10[1]].a)) & 0xfffffff8);
            v10[1] = (v10[1] + 1);
        }
        M(s32, v4, 0x213c)++;
        break;
    case 4:
        v10[3] = ((u8 *)v20);
        v10[2] = (v4 + 72);
        v10[1] = 0;
        while (v10[1] < 3) {
            njSetTextureInfo(v10[3], PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v10[1] + 15)), 0, 0, 0);
            njSetTextureName(v10[2], v10[3], 0, 0x40000000);
            v10[1] = (v10[1] + 1);
            v10[2] = (v10[2] + 12);
            v10[3] = (v10[3] + 44);
        }
        M(s32, v4, 0x40) = (v4 + 72);
        M(s32, v4, 0x44) = 3;
        njLoadTexture((v4 + 64));
        M(s32, v4, 0x213c)++;
        break;
    case 5:
        if (BankLoadAsync(0x34b, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x213c) = 0;
        }
        break;
    }
}
