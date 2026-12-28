#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108384[];

void func_01908FB0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x18)) {
    case 1:
        ArchiveReadAsync(6, 51, 0);
        M(s32, v4, 0x18)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 1);
            M(s32, v4, 0x8) = func_0010F748(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 2);
            M(s32, v4, 0xc) = func_0010F748(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 3);
            M(s32, v4, 0x10) = func_0010F748(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 4);
            M(s32, v4, 0x14) = func_0010F748(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)D_00108384), 5);
            *(s32 *)v4 = func_0010F748(((u8 *)&v8));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)D_00108384), 6);
            M(s32, v4, 0x18)++;
        }
        break;
    case 3:
        if (BankLoadAsync(0x355, PackEntry(*(s32 *)(*(s32 *)D_00108384), 0))) {
            BattleFree(*(s32 *)(*(s32 *)D_00108384));
            M(s32, v4, 0x18) = 0;
        }
        break;
    }
}
