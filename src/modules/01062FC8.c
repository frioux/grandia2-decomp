#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108384[];

void func_01062FC8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x58)) {
    case 1:
        ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 11), 0);
        M(s32, v4, 0x58)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 0);
            *(s32 *)v4 = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 2);
            M(s32, v4, 0x8) = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 3);
            M(s32, v4, 0xc) = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 4);
            M(s32, v4, 0x10) = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 5);
            M(s32, v4, 0x14) = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 6);
            M(s32, v4, 0x18) = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 7);
            M(s32, v4, 0x1c) = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 8);
            M(s32, v4, 0x20) = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 9);
            M(s32, v4, 0x24) = func_0010F748(((u8 *)&vC));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108384), 1);
            M(s32, v4, 0x58)++;
        }
        break;
    case 3:
        if (BankLoadAsync(0x35b, PackEntry(*(s32 *)(*(s32 *)D_00108384), 10))) {
            BattleFree(*(s32 *)(*(s32 *)D_00108384));
            M(s32, v4, 0x58) = 0;
        }
        break;
    }
}
