#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01A41C88(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    u8 v20[0x30];
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x85c)) {
    case 1:
        ArchiveReadAsync(6, 162, 0);
        M(s32, v4, 0x85c)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v10[0] = ((u8 *)v20);
            vC = (v4 + 8);
            v8 = 0;
            while (v8 <= 0) {
                njSetTextureInfo(v10[0], PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v8 + 1)), 0, 0, 0);
                njSetTextureName(vC, v10[0], 0, 0x40000000);
                v8 = (v8 + 1);
                vC = (vC + 12);
                v10[0] = (v10[0] + 44);
            }
            M(s32, v4, 0x14) = (v4 + 8);
            M(s32, v4, 0x18) = 1;
            njLoadTexture((v4 + 20));
            M(s32, v4, 0x85c)++;
        }
        break;
    case 3:
        v10[0] = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
        M(s32, v4, 0x1c) = BtlChunkUnpackAlloc(((u8 *)v10));
        *(s32 *)(M(s32, v4, 0x1c)) = ((*(s32 *)(M(s32, v4, 0x1c))) & 0xfffffff8);
        M(s32, v4, 0x85c)++;
        break;
    case 4:
        if (BankLoadAsync(0x761, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x85c)++;
        }
        break;
    case 5:
        if (ArchiveReadAsync(6, 163, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x85c) = 0;
        }
        break;
    }
}
