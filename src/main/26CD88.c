#include "common.h"

typedef struct {
    f32 v[7];
} E;
extern s32 D_00845B48;
extern E D_00845B50[];
extern f32 D_002E6BC0;
extern f32 D_002E6BC4;
extern f32 D_002E6BB8;
extern f32 D_002E6BBC;
extern f32 D_002E6B08[];
extern char D_003FE020[];
extern void func_002A6A80(const char *);

E *__th_get_pkt_screen_idx(void) {
    E *e = D_00845B50;
    s32 i;
    E **slot; /* the odd return is needed to match */
    for (i = 0; i < D_00845B48; i++, e++) {
        if (e->v[0] == D_002E6BC0 && e->v[1] == D_002E6BC4 && e->v[2] == D_002E6BB8 && e->v[3] == D_002E6BBC
            && e->v[4] == D_002E6B08[0] && e->v[5] == D_002E6B08[3] && e->v[6] == D_002E6B08[4]) {
            return e;
        }
    }
    if (D_00845B48 + 1 >= 0xA) {
        func_002A6A80(D_003FE020);
        for (;;) {
        }
    }
    i = D_00845B48++;
    e = &D_00845B50[i];
    e->v[0] = D_002E6BC0;
    e->v[1] = D_002E6BC4;
    e->v[2] = D_002E6BB8;
    e->v[3] = D_002E6BBC;
    e->v[4] = D_002E6B08[0];
    e->v[5] = D_002E6B08[3];
    e->v[6] = D_002E6B08[4];
    return *(slot = &e);
}
