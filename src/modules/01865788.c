#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01865788(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x30];
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x854)) {
    case 1:
        ArchiveReadAsync(5, 0x150, 0);
        M(s32, v4, 0x854)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v10 = ((u8 *)v20);
            vC = v4;
            v8 = 0;
            while (v8 <= 0) {
                njSetTextureInfo(v10, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v8 + 1)), 0, 0, 0);
                njSetTextureName(vC, v10, 0, 0x40000000);
                v8 = (v8 + 1);
                vC = (vC + 12);
                v10 = (v10 + 44);
            }
            M(s32, v4, 0xc) = v4;
            M(s32, v4, 0x10) = 1;
            njLoadTexture((v4 + 12));
            M(s32, v4, 0x854)++;
        }
        break;
    case 3:
        v10 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
        M(s32, v4, 0x14) = BtlChunkUnpackAlloc(((u8 *)&v10));
        *(s32 *)(M(s32, v4, 0x14)) = ((*(s32 *)(M(s32, v4, 0x14))) & 0xfffffff8);
        M(s32, v4, 0x854)++;
        break;
    case 4:
        if (BankLoadAsync(0x761, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x854) = 0;
        }
        break;
    }
}
