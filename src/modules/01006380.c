#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108384[];

void func_01006380(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x16c)) {
    case 1:
        ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 12), 0);
        M(s32, v4, 0x16c)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 1);
            *(s32 *)v4 = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 3);
            M(s32, v4, 0x8) = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 5);
            M(s32, v4, 0x10) = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 7);
            M(s32, v4, 0x18) = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 9);
            M(s32, v4, 0x20) = func_0010F748(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)D_00108384), 11);
            M(s32, v4, 0x28) = func_0010F748(((u8 *)&vC));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108384), 2);
            M(s32, v4, 0xc) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108384), 4);
            M(s32, v4, 0x14) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108384), 6);
            M(s32, v4, 0x1c) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108384), 8);
            M(s32, v4, 0x24) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108384), 10);
            M(s32, v4, 0x2c) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108384), 12);
            M(s32, v4, 0x16c)++;
        }
        break;
    case 3:
        v10[0] = PackEntry(*(s32 *)(*(s32 *)D_00108384), 13);
        M(s32, v4, 0x30) = func_0010F748(((u8 *)v10));
        M(s32, v4, 0x34) = func_0010F748(((u8 *)v10));
        *(s32 *)(M(s32, v4, 0x34)) = ((*(s32 *)(M(s32, v4, 0x34))) & 0xfffffff8);
        v10[0] = PackEntry(*(s32 *)(*(s32 *)D_00108384), 14);
        M(s32, v4, 0x38) = func_0010F748(((u8 *)v10));
        M(s32, v4, 0x3c) = func_0010F748(((u8 *)v10));
        *(s32 *)(M(s32, v4, 0x3c)) = ((*(s32 *)(M(s32, v4, 0x3c))) & 0xfffffff8);
        v10[0] = PackEntry(*(s32 *)(*(s32 *)D_00108384), 15);
        M(s32, v4, 0x40) = func_0010F748(((u8 *)v10));
        *(s32 *)(M(s32, v4, 0x40)) = ((*(s32 *)(M(s32, v4, 0x40))) & 0xfffffff8);
        func_0010F878(*(s32 *)(*(s32 *)D_00108384), M(s32, v4, 0x30));
        func_0010F878(*(s32 *)(*(s32 *)D_00108384), M(s32, v4, 0x38));
        M(s32, v4, 0x16c)++;
        break;
    case 4:
        if (BankLoadAsync(0x34a, PackEntry(*(s32 *)(*(s32 *)D_00108384), 0))) {
            BattleFree(*(s32 *)(*(s32 *)D_00108384));
            M(s32, v4, 0x16c) = 0;
        }
        break;
    }
}
