#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_010734C8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x164)) {
    case 1:
        ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 11), 0);
        M(s32, v4, 0x164)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(M(s32, v4, 0xc)) = ((*(s32 *)(M(s32, v4, 0xc))) & 0xfffffff8);
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 15);
            M(s32, v4, 0x3c) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x40) = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(M(s32, v4, 0x40)) = ((*(s32 *)(M(s32, v4, 0x40))) & 0xfffffff8);
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x8));
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x3c));
            M(s32, v4, 0x164)++;
        }
        break;
    case 3:
        v14 = 1;
        while (v14 < 12) {
            v10 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v14 + 3));
            ((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[v14].a = BtlChunkUnpackAlloc(((u8 *)&v10));
            *(s32 *)(((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[v14].a) = ((*(s32 *)(((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[v14].a)) & 0xfffffff8);
            v10 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v14 + 15));
            ((struct { u8 pad[64]; struct { s32 a; } e[1]; } *)v4)->e[v14].a = BtlChunkUnpackAlloc(((u8 *)&v10));
            *(s32 *)(((struct { u8 pad[64]; struct { s32 a; } e[1]; } *)v4)->e[v14].a) = ((*(s32 *)(((struct { u8 pad[64]; struct { s32 a; } e[1]; } *)v4)->e[v14].a)) & 0xfffffff8);
            v14 = (v14 + 1);
        }
        M(s32, v4, 0x164)++;
        break;
    case 4:
        v14 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 27);
        M(s32, v4, 0x70) = BtlChunkUnpackAlloc(((u8 *)&v14));
        M(s32, v4, 0x74) = BtlChunkUnpackAlloc(((u8 *)&v14));
        *(s32 *)(M(s32, v4, 0x74)) = ((*(s32 *)(M(s32, v4, 0x74))) & 0xfffffff8);
        v14 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 28);
        M(s32, v4, 0x78) = BtlChunkUnpackAlloc(((u8 *)&v14));
        v14 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 29);
        M(s32, v4, 0x7c) = BtlChunkUnpackAlloc(((u8 *)&v14));
        M(s32, v4, 0x80) = BtlChunkUnpackAlloc(((u8 *)&v14));
        *(s32 *)(M(s32, v4, 0x80)) = ((*(s32 *)(M(s32, v4, 0x80))) & 0xfffffff8);
        v14 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 30);
        M(s32, v4, 0x84) = BtlChunkUnpackAlloc(((u8 *)&v14));
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x70));
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x7c));
        M(s32, v4, 0x164)++;
        break;
    case 5:
        if (BankLoadAsync(0x35f, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x164) = 0;
        }
        break;
    }
}
