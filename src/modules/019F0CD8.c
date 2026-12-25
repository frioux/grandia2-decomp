#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00108114[];
extern u8 D_001082F8[];

void func_019F0CD8(s32 a0) {
    s32 v4;
    v4 = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 28);
    M(Block12, ((*(s32 *)D_001082F8) + 0xba4), 128) = *(Block12 *)v4;
    v4 = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 38);
    M(Block12, ((*(s32 *)D_001082F8) + 0xdf8), 128) = *(Block12 *)v4;
    v4 = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 33);
    M(Block12, ((*(s32 *)D_001082F8) + 0x104c), 128) = *(Block12 *)v4;
}
