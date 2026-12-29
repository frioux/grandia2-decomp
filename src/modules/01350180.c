#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01350180(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0xa4)) {
    case 1:
        ArchiveReadAsync(5, ((((*(s32 *)v8) - (*(s32 *)v8 < 51 ? 1 : 21)) * 5) + 2), 0);
        M(s32, v4, 0xa4)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(M(s32, v4, 0x8)) = ((*(s32 *)(M(s32, v4, 0x8))) & 0xfffffff8);
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
            M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x10) = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(M(s32, v4, 0x10)) = ((*(s32 *)(M(s32, v4, 0x10))) & 0xfffffff8);
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 9);
            M(s32, v4, 0x24) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x28) = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(M(s32, v4, 0x28)) = ((*(s32 *)(M(s32, v4, 0x28))) & 0xfffffff8);
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0xc));
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x24));
            M(s32, v4, 0xa4)++;
        }
        break;
    case 3:
        v10[1] = 1;
        while (v10[1] < 5) {
            v10[0] = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v10[1] + 4));
            ((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[v10[1]].a = BtlChunkUnpackAlloc(((u8 *)v10));
            *(s32 *)(((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[v10[1]].a) = ((*(s32 *)(((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[v10[1]].a)) & 0xfffffff8);
            v10[0] = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v10[1] + 9));
            ((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[v10[1]].a = BtlChunkUnpackAlloc(((u8 *)v10));
            *(s32 *)(((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[v10[1]].a) = ((*(s32 *)(((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[v10[1]].a)) & 0xfffffff8);
            v10[1] = (v10[1] + 1);
        }
        M(s32, v4, 0xa4)++;
        break;
    case 4:
        if (BankLoadAsync(0x7e5, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 14))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0xa4) = 0;
        }
        break;
    }
}
