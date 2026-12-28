#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_016B0068(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
    u8 v10[0x30];
    s32 v40;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    u8 v50[0x30];
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 39, 0);
        (*(s32 *)a1)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a1)++;
        }
        break;
    case 3:
        if (BankLoadAsync(0x7f8, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            (*(s32 *)a1)++;
        }
        break;
    case 4:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1), 0, 0, 0);
        njSetTextureName((a1 + 8), ((u8 *)v10), 0, 0x40000000);
        M(s32, a1, 0x14) = (a1 + 8);
        M(s32, a1, 0x18) = 1;
        njLoadTexture((a1 + 20));
        (*(s32 *)a1)++;
        break;
    case 5:
        v40 = 0;
        while (v40 < 6) {
            njSetTextureInfo(((u8 *)v50), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v40 + 2)), 0, 0, 0);
            njSetTextureName((s32)((u8 *)&((struct { u8 pad[28]; struct { u8 b[12]; } e[1]; } *)a1)->e[v40]), ((u8 *)v50), 0, 0x40000000);
            ((struct { u8 pad[100]; struct { s32 a; u8 p[4]; } e[1]; } *)a1)->e[v40].a = (s32)((u8 *)&((struct { u8 pad[28]; struct { u8 b[12]; } e[1]; } *)a1)->e[v40]);
            ((struct { u8 pad[104]; struct { s32 a; u8 p[4]; } e[1]; } *)a1)->e[v40].a = 1;
            njLoadTexture((s32)((u8 *)&((struct { u8 pad[100]; struct { u8 b[8]; } e[1]; } *)a1)->e[v40]));
            v40 = (v40 + 1);
        }
        (*(s32 *)a1)++;
        break;
    case 6:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        *(s32 *)a1 = 0;
        break;
    }
}
