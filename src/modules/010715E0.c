#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 gPartyMovesPtr[];
extern u8 btlReadBufferPtr[];
extern u8 btlMoveVoicesPtr[];

void func_010715E0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s8 v10[16];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x54)) {
    case 1:
        VoicePlayStream(*(s16 *)(({ (((*(s32 *)(*(s32 *)btlMoveVoicesPtr)) + ((*(s32 *)v8) * 160)) - 160); }) + ({ ((M(s32, a0, 0x78)) - 1) * 4 + ((((f32)syRand()) / 32768.0f) < 0.5f ? 0 : 2); })));
        M(s32, v4, 0x54)++;
        break;
    case 2:
        switch (M(s8, ((*(s32 *)(*(s32 *)gPartyMovesPtr)) + ((M(s32, a0, 0x78)) * 108)), 0x17)) {
        case 6:
        case 3:
        case 10:
            if (ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 9), 0)) {
                M(s32, v4, 0x54)++;
            }
            break;
        default:
            if (ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 8), 0)) {
                M(s32, v4, 0x54)++;
            }
            break;
        }
        break;
    case 3:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, v4, 0x54)++;
        break;
    case 4:
        sdGetStatus(125, ((u8 *)v10));
        if (v10[0] == 2) {
            M(s32, v4, 0x54) = 0;
        }
        break;
    }
}
