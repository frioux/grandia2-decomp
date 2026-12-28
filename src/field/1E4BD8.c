#include "common.h"

typedef struct MapPathSmall {
    f32 x[64];
    f32 y[64];
    f32 z[64];
} MapPathSmall;

typedef struct MapPathBig {
    f32 x[0x220];
    f32 y[0x220];
    f32 z[0x220];
} MapPathBig;

typedef struct MapPathWork {
    f32 x[20];
    f32 y[20];
    f32 z[20];
    f32 e[20];
    f32 c[20];
    f32 px[0x220];
    f32 py[0x220];
    f32 pz[0x220];
    MapPathSmall small[8];
    MapPathBig big[8];
    s16 smallUsed[8];
    s16 bigUsed[8];
} MapPathWork;
extern MapPathWork *D_002390EC;
extern s32 D_00246F10;
extern s32 D_00246F14;
s32 func_001E4E80(f32 **, f32 **, s32);
void MapPathTessellate(void);
typedef struct {
    f32 *x;
    f32 *y;
    f32 *z;
    f32 *e;
} SegIn;
typedef struct {
    f32 *x;
    f32 *y;
    f32 *z;
} SegOut;
s32 func_001E5D88(SegIn *, SegOut *, s32);
void MapPathTessellate(void) {
    SegIn si;
    SegOut so;
    MapPathWork *w;
    s32 i;
    s32 out;
    s32 n;
    s32 type;
    s32 j;

    i = 0;
    out = 0;
    while (i < D_00246F10) {
        if (i == D_00246F10 - 1) {
            D_002390EC->px[out] = D_002390EC->x[i];
            D_002390EC->py[out] = D_002390EC->y[i];
            D_002390EC->pz[out] = D_002390EC->z[i];
            out++;
            break;
        }
        w = D_002390EC;
        si.x = &w->x[i];
        si.y = &w->y[i];
        si.z = &w->z[i];
        si.e = &w->e[i];
        so.x = &w->px[out];
        so.y = &w->py[out];
        so.z = &w->pz[out];
        i++;
        type = (s32)w->c[i];
        i++;
        n = 2;
        while (i < D_00246F10 && type == (s32)D_002390EC->c[i]) {
            type = (s32)D_002390EC->c[i];
            i++;
            n++;
        }
        if (type == 0) {
            for (j = 0; j < n; j++) {
                so.x[j] = si.x[j];
                so.y[j] = si.y[j];
                so.z[j] = si.z[j];
            }
            out += n;
        } else {
            if (type == 1 || n < 3) {
                out += func_001E5D88(&si, &so, n) / 3;
            } else {
                out += func_001E4E80(&si, &so, n) / 3;
            }
        }
        if (i >= D_00246F10) break;
        i--;
        out--;
    }
    D_00246F14 = out;
}
