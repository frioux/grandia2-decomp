#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlReadBufferPtr[];

void func_019F4FD0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s8 v10[16];
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x8)) {
    case 1:
        v8 = M(s32, a0, 0x11c);
        vC = ((*(s32 *)btlUnitsPtr) + ((*(s32 *)(M(s32, a0, 0x11c))) * 0x254));
        VoicePlayStream(*(s16 *)(({ register s32 b = M(s32, v8, 0x97c); b; }) + ({ ((((M(s32, vC, 0x78)) - 1) * 4) + ((((f32)syRand()) / 32768.0f) < 0.5f ? 0 : 2)); })));
        M(s32, v4, 0x8)++;
        break;
    case 2:
        switch (*(s32 *)(M(s32, a0, 0x11c))) {
        case 5:
            ArchiveReadAsync(6, 154, 0);
            break;
        case 6:
            ArchiveReadAsync(6, 155, 0);
            break;
        case 7:
            ArchiveReadAsync(6, 156, 0);
            break;
        }
        M(s32, v4, 0x8)++;
        break;
    case 3:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x8)++;
        }
        break;
    case 4:
        sdGetStatus(125, ((u8 *)v10));
        if (v10[0] == 2) {
            M(s32, v4, 0x8) = 0;
        }
        break;
    }
}
