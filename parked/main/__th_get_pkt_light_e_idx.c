/* score 140: the count of sources is kept in another register when one is added. */
#include "common.h"

typedef struct  {
    f32 color[4];
    f32 dir[3];
    f32 power;
} Source;
extern Source D_00855500[];
extern s32 D_008554FC;
extern f32 D_002E71C4;
extern f32 D_002E71C8;
extern f32 D_002E71CC;
extern f32 D_002E71D0;
extern f32 D_002E71D4;
extern f32 D_002E71D8;
extern f32 D_002E71DC;
extern f32 D_002E71E0;
extern f32 D_002E71E4;
extern f32 D_002E71E8;
extern f32 D_002E71EC;
extern f32 D_002E71F0;
extern f32 D_002E71F4;
extern f32 D_002E71F8;
extern f32 D_002E71FC;
extern f32 D_002E7200;
extern char D_003FE058[];

void scePrintf();

Source *__th_get_pkt_light_e_idx(s32 kind) {
    Source *source;
    s32 i;
    source = D_00855500;
    if (kind == 0x16) {
        for (i = 0; i < D_008554FC; i++, source++) {
            if ((((((((source->color[0] == D_002E71D0) && (source->color[1] == D_002E71D4)) && (source->color[2] == D_002E71D8)) && (source->color[3] == D_002E71DC)) && (source->power == D_002E71E0)) && (source->dir[0] == D_002E71C4)) && (source->dir[1] == D_002E71C8)) && (source->dir[2] == D_002E71CC)) {
                return source;
            }
        }
    } else
        if (kind == 0x1E) {
        for (i = 0; i < D_008554FC; i++, source++) {
            if ((((((((source->color[0] == D_002E71F0) && (source->color[1] == D_002E71F4)) && (source->color[2] == D_002E71F8)) && (source->color[3] == D_002E71FC)) && (source->power == D_002E7200)) && (source->dir[0] == D_002E71E4)) && (source->dir[1] == D_002E71E8)) && (source->dir[2] == D_002E71EC)) {
                return source;
            }
        }
    }
    i = D_008554FC;
    do {
        if (i >= 0x14) {
            scePrintf(D_003FE058, i, 0);
            return D_00855500;
        }
    }
    while (0);
    source = &D_00855500[i];
    D_008554FC = i + 1;
    do {
    }
    while (0);
    if (kind == 0x16) {
        source->color[0] = D_002E71D0;
        source->color[1] = D_002E71D4;
        source->color[2] = D_002E71D8;
        source->color[3] = D_002E71DC;
        source->power = D_002E71E0;
        source->dir[0] = D_002E71C4;
        source->dir[1] = D_002E71C8;
        source->dir[2] = D_002E71CC;
    } else
        if (kind == 0x1E) {
        source->color[0] = D_002E71F0;
        source->color[1] = D_002E71F4;
        source->color[2] = D_002E71F8;
        source->color[3] = D_002E71FC;
        source->power = D_002E7200;
        source->dir[0] = D_002E71E4;
        source->dir[1] = D_002E71E8;
        source->dir[2] = D_002E71EC;
    }
    return source;
}
