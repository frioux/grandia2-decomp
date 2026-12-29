#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01934420(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    s8 v10;
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x8)) {
    case 1:
        v8 = M(s32, a0, 0x11c);
        VoicePlayStream(*(s16 *)(({ register s32 b = M(s32, v8, 0xaac); b; }) + ({ ((((M(s32, a0, 0x78)) - 1) * 4) + ((((f32)syRand()) / 32768.0f) < 0.5f ? 0 : 2)); })));
        M(s32, v4, 0x8)++;
        break;
    case 2:
        ArchiveReadAsync(6, 68, 0);
        M(s32, v4, 0x8)++;
        break;
    case 3:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x8)++;
        }
        break;
    case 4:
        sdGetStatus(125, ((u8 *)&v10));
        if (v10 == 2) {
            M(s32, v4, 0x8) = 0;
        }
        break;
    }
}
