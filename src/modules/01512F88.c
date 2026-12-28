#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01512640(s32);

void func_01512F88(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = (a0 + 0x37e0);
    if (*(s32 *)v4) {
        switch (*(s32 *)v4) {
        case 1:
            if (!(M(s32, a0, 0x14))) {
                v8 = 0;
                while (v8 < 3) {
                    if (((struct { u8 pad[20]; struct { s32 a; u8 p[240]; } e[1]; } *)v4)->e[v8].a != 10) break;
                    v8 = (v8 + 1);
                }
                if (v8 >= 3) {
                    *(s32 *)v4 = 10;
                }
            } else {
                *(s32 *)v4 = 10;
            }
            break;
        case 10:
            break;
        case 11:
            v8 = 0;
            while (v8 < 3) {
                ((struct { u8 pad[20]; struct { s32 a; u8 p[240]; } e[1]; } *)v4)->e[v8].a++;
                v8 = (v8 + 1);
            }
            (*(s32 *)v4)++;
            break;
        case 12:
            break;
        }
        if (!(M(s32, a0, 0x14))) {
            func_01512640(v4);
        }
    }
}
