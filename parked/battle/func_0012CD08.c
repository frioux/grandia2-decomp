/* Parked: score 235. Moves the pieces of a burst; two loop registers and the store order differ. */
#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0;
    s32 frame;
    f32 x;
    u8 padC[4];
    f32 z;
    f32 dx[8];
    f32 dz[8];
    struct Piece12CD08 *piece[8];
} Burst12CD08;

typedef struct Piece12CD08 {
    f32 alpha;
    u8 pad4[0xC];
    f32 x;
    u8 pad14[4];
    f32 z;
    s32 frame;
} Piece12CD08;

extern Burst12CD08 *D_16E958[];
extern void func_0010F570(void *);

/* Moves a burst's eight pieces outward and frees it after 24 frames. */
void func_0012CD08(s32 index) {
    Burst12CD08 *burst = D_16E958[index];
    f32 reach;
    s32 i;

    reach = (*(f32 (**)(s32))0x100A44)((s32)(burst->frame * 682.6667f));
    for (i = 0; i < 8; i++) {
//{
        Piece12CD08 *piece = burst->piece[i];

        if (piece != NULL) {
            piece->x = burst->x + burst->dx[i] * reach;
            piece->frame = burst->frame;
            piece->alpha -= 0.041666668f;
            piece->z = burst->z + burst->dz[i] * reach;
        }
//|
        if (burst->piece[i] != NULL) {
            burst->piece[i]->x = burst->x + burst->dx[i] * reach;
            burst->piece[i]->frame = burst->frame;
            burst->piece[i]->alpha -= 0.041666668f;
            burst->piece[i]->z = burst->z + burst->dz[i] * reach;
        }
//|
        Piece12CD08 *piece = burst->piece[i];

        if (piece != NULL) {
            piece->x = reach * burst->dx[i] + burst->x;
            piece->frame = burst->frame;
            piece->alpha -= 0.041666668f;
            piece->z = reach * burst->dz[i] + burst->z;
        }
//}
    }
    if (++burst->frame >= 0x18) {
        for (i = 0; i < 8; i++) {
            if (burst->piece[i] != NULL) {
                burst->piece[i]->alpha = 0.0f;
            }
        }
        func_0010F570(D_16E958[index]);
        D_16E958[index] = NULL;
    }
}
