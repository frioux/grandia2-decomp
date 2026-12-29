#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01000200(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0xdc)) {
    case 1:
        ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 10), 0);
        M(s32, v4, 0xdc)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(*(s32 *)v4) = ((*(s32 *)(*(s32 *)v4)) & 0xfffffff8);
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
            M(s32, v4, 0x4) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x8) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            M(s32, v4, 0xdc)++;
        }
        break;
    case 3:
        if (BankLoadAsync(0x348, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0xdc) = 0;
        }
        break;
    }
}
