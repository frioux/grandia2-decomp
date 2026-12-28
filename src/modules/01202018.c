#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108384[];

void func_01202018(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x20)) {
    case 1:
        ArchiveReadAsync(5, ((((*(s32 *)v8) - (*(s32 *)v8 < 51 ? 1 : 21)) * 5) + 3), 0);
        M(s32, v4, 0x20)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, v4, 0x20)++;
        }
        break;
    case 3:
        vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 0);
        *(s32 *)v4 = func_0010F748(((u8 *)&vC));
        M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108384), 1);
        M(s32, v4, 0x20)++;
        break;
    case 4:
        if (BankLoadAsync(0x7df, PackEntry(*(s32 *)(*(s32 *)D_00108384), 3))) {
            M(s32, v4, 0x20)++;
        }
        break;
    case 5:
        vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 4);
        M(s32, v4, 0xc) = func_0010F748(((u8 *)&vC));
        M(s32, v4, 0x8) = func_0010F748(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0x8)) = ((*(s32 *)(M(s32, v4, 0x8))) & 0xfffffff8);
        func_0010F878(*(s32 *)(*(s32 *)D_00108384), M(s32, v4, 0xc));
        M(s32, v4, 0x20)++;
        break;
    case 6:
        vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 5);
        M(s32, v4, 0x14) = func_0010F748(((u8 *)&vC));
        M(s32, v4, 0x10) = func_0010F748(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0x10)) = ((*(s32 *)(M(s32, v4, 0x10))) & 0xfffffff8);
        func_0010F878(*(s32 *)(*(s32 *)D_00108384), M(s32, v4, 0x14));
        M(s32, v4, 0x20)++;
        break;
    case 7:
        vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 6);
        M(s32, v4, 0x1c) = func_0010F748(((u8 *)&vC));
        M(s32, v4, 0x18) = func_0010F748(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0x18)) = ((*(s32 *)(M(s32, v4, 0x18))) & 0xfffffff8);
        func_0010F878(*(s32 *)(*(s32 *)D_00108384), M(s32, v4, 0x1c));
        M(s32, v4, 0x20)++;
        break;
    case 8:
        BattleFree(*(s32 *)(*(s32 *)D_00108384));
        M(s32, v4, 0x20) = 0;
        break;
    }
}
