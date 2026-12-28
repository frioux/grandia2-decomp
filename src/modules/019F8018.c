#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108384[];

void func_019F8018(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x64)) {
    case 1:
        ArchiveReadAsync(6, 151, 0);
        M(s32, v4, 0x64)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 0);
            *(s32 *)v4 = func_0010F748(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 3);
            M(s32, v4, 0x8) = func_0010F748(((u8 *)&v8));
            M(s32, v4, 0xc) = func_0010F748(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0xc)) = ((*(s32 *)(M(s32, v4, 0xc))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 4);
            M(s32, v4, 0x10) = func_0010F748(((u8 *)&v8));
            M(s32, v4, 0x14) = func_0010F748(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x14)) = ((*(s32 *)(M(s32, v4, 0x14))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 5);
            M(s32, v4, 0x18) = func_0010F748(((u8 *)&v8));
            M(s32, v4, 0x1c) = func_0010F748(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x1c)) = ((*(s32 *)(M(s32, v4, 0x1c))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 7);
            M(s32, v4, 0x20) = func_0010F748(((u8 *)&v8));
            M(s32, v4, 0x24) = func_0010F748(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x24)) = ((*(s32 *)(M(s32, v4, 0x24))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 8);
            M(s32, v4, 0x28) = func_0010F748(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 9);
            M(s32, v4, 0x2c) = func_0010F748(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x2c)) = ((*(s32 *)(M(s32, v4, 0x2c))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 10);
            M(s32, v4, 0x30) = func_0010F748(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 11);
            M(s32, v4, 0x34) = func_0010F748(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x34)) = ((*(s32 *)(M(s32, v4, 0x34))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 12);
            M(s32, v4, 0x38) = func_0010F748(((u8 *)&v8));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108384), 1);
            M(s32, v4, 0x64)++;
        }
        break;
    case 3:
        func_0010F878(*(s32 *)(*(s32 *)D_00108384), M(s32, v4, 0x8));
        func_0010F878(*(s32 *)(*(s32 *)D_00108384), M(s32, v4, 0x10));
        func_0010F878(*(s32 *)(*(s32 *)D_00108384), M(s32, v4, 0x18));
        func_0010F878(*(s32 *)(*(s32 *)D_00108384), M(s32, v4, 0x20));
        M(s32, v4, 0x64)++;
        break;
    case 4:
        if (BankLoadAsync(0xb12, PackEntry(*(s32 *)(*(s32 *)D_00108384), 2))) {
            BattleFree(*(s32 *)(*(s32 *)D_00108384));
            M(s32, v4, 0x64) = 0;
        }
        break;
    }
}
