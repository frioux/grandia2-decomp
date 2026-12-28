#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern u8 D_001082E4[];
extern u8 D_001082EC[];
extern u8 D_001082F8[];
extern u8 D_00108338[];
extern s32 func_01790538();

s32 func_01790000(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    s32 v10;
    s32 v14;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(108);
    v4 = M(s32, a0, 0x14);
    v10 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[M(s32, M(s32, a0, 0x18), 0x58)]);
    if (*(s32 *)(M(s32, a0, 0x18)) < 4) {
        if (M(s32, M(s32, a0, 0x18), 0x48) == 163) {
            M(f32, v4, 0x44) = ((f32)(M(s16, ((*(s32 *)(*(s32 *)D_001082E4)) + (M(s32, (s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)D_001082E4)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x48))), 0x4)));
        } else {
            M(f32, v4, 0x44) = ((f32)(M(s16, (s32)((u8 *)&((struct { u8 b[108]; } *)(*(s32 *)(*(s32 *)D_001082EC)))[M(s32, M(s32, a0, 0x18), 0x78)]), 0x1c)));
        }
    } else {
        v14 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, M(s32, a0, 0x18), 0x120)))->e[M(s32, M(s32, a0, 0x18), 0x74)]);
        M(f32, v4, 0x44) = ((f32)(M(s16, v14, 0x24)));
    }
    v14 = 1;
    v10 = 0;
    while (v10 < 12) {
        if (((*(s32 *)(*(s32 *)D_00108338)) & v14)) {
            ((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 1;
        } else {
            ((struct { u8 pad[20]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 0;
        }
        v10 = (v10 + 1);
        v14 = (v14 << 1);
    }
    return func_01790538;
}
