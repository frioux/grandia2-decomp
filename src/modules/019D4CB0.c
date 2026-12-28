#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108384[];

void func_019D4CB0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0xac)) {
    case 1:
        ArchiveReadAsync(6, 126, 0);
        M(s32, v4, 0xac)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 0);
            M(s32, v4, 0x18) = func_0010F748(((u8 *)&v8));
            M(s32, v4, 0x1c) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108384), 1);
            M(s32, v4, 0xac)++;
        }
        break;
    case 3:
        vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 2);
        *(s32 *)v4 = func_0010F748(((u8 *)&vC));
        M(s32, v4, 0x8) = func_0010F748(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0x8)) = ((*(s32 *)(M(s32, v4, 0x8))) & 0xfffffff8);
        vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 3);
        M(s32, v4, 0x4) = func_0010F748(((u8 *)&vC));
        M(s32, v4, 0xc) = func_0010F748(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0xc)) = ((*(s32 *)(M(s32, v4, 0xc))) & 0xfffffff8);
        vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 4);
        M(s32, v4, 0x10) = func_0010F748(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0x10)) = ((*(s32 *)(M(s32, v4, 0x10))) & 0xfffffff8);
        vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 5);
        M(s32, v4, 0x14) = func_0010F748(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0x14)) = ((*(s32 *)(M(s32, v4, 0x14))) & 0xfffffff8);
        func_0010F878(*(s32 *)(*(s32 *)D_00108384), *(s32 *)v4);
        func_0010F878(*(s32 *)(*(s32 *)D_00108384), M(s32, v4, 0x4));
        BattleFree(*(s32 *)(*(s32 *)D_00108384));
        M(s32, v4, 0xac) = 0;
        break;
    }
}
