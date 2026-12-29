#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_011C01F0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (*(s32 *)v4) {
    case 1:
        ArchiveReadAsync(5, ((((*(s32 *)v8) - (*(s32 *)v8 < 51 ? 1 : 21)) * 5) + 3), 0);
        (*(s32 *)v4)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)v4)++;
        }
        break;
    case 3:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        M(s32, v4, 0x4) = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0x8) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        (*(s32 *)v4)++;
        (*(s32 *)v4)++;
        break;
    case 4:
        (*(s32 *)v4)++;
        break;
    case 5:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
        M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0xc)) = ((*(s32 *)(M(s32, v4, 0xc))) & 0xfffffff8);
        (*(s32 *)v4)++;
        break;
    case 6:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        *(s32 *)v4 = 0;
        break;
    }
}
