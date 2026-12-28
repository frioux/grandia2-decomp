#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108384[];

void func_015F0070(s32 a0, s32 a1) {
    s32 v8;
    switch (M(s32, a1, 0x18)) {
    case 1:
        ArchiveReadAsync(3, 27, 0);
        M(s32, a1, 0x18)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, a1, 0x18)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 0);
        *(s32 *)a1 = func_0010F748(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 1);
        M(s32, a1, 0x4) = func_0010F748(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 4);
        M(s32, a1, 0x8) = func_0010F748(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 5);
        M(s32, a1, 0xc) = func_0010F748(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 6);
        M(s32, a1, 0x10) = func_0010F748(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 7);
        M(s32, a1, 0x14) = func_0010F748(((u8 *)&v8));
        M(s32, a1, 0x18)++;
        break;
    case 4:
        if (BankLoadAsync(0x7ec, PackEntry(*(s32 *)(*(s32 *)D_00108384), 8))) {
            M(s32, a1, 0x18)++;
        }
        break;
    case 5:
        BattleFree(*(s32 *)(*(s32 *)D_00108384));
        M(s32, a1, 0x18) = 0;
        break;
    }
}
