#include "common.h"

typedef struct {
    f32 fade;
    u8 pad4[0xC];
    f32 x;                  /* +0x10 */
    f32 y;
    f32 z;
    s32 time;               /* +0x1C */
} Piece0012CE48;

typedef struct {
    s32 unk0;
    s32 time;               /* +0x4 */
    f32 x;                  /* +0x8 */
    s32 unkC;
    f32 z;                  /* +0x10 */
    f32 reachX[2];          /* +0x14 */
    f32 reachZ[2];          /* +0x1C */
    Piece0012CE48 *piece[4]; /* +0x24 */
} Burst0012CE48;

extern Burst0012CE48 *ptclBtlDustGroups[];
extern void BattleFree(void *);

/* Moves the four pieces of a burst, and frees it after twenty-four frames. */
void PtclBtlDustSprayUpdate(s32 index) {
    Burst0012CE48 *burst = ptclBtlDustGroups[index];
    Piece0012CE48 *piece;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        piece = burst->piece[i];
        if (piece != NULL) {
            piece->x = burst->x + burst->reachX[i / 2] * (*(f32 (**)(s32))0x100A44)((s32)(burst->time * 682.6667f));
            piece->z = burst->z + burst->reachZ[i / 2] * (*(f32 (**)(s32))0x100A44)((s32)(burst->time * 682.6667f));
            if (i & 1) {
                piece->x += burst->reachX[i / 2] * 0.25f;
                piece->z += burst->reachZ[i / 2] * 0.25f;
            }
            piece->fade -= 1.0f / 24.0f;
            piece->time = burst->time;
        }
    }
    if (++burst->time >= 24) {
        for (j = 0; j < 4; j++) {
            if (burst->piece[j] != NULL) {
                *(s32 *)burst->piece[j] = 0;
            }
        }
        BattleFree(ptclBtlDustGroups[index]);
        ptclBtlDustGroups[index] = NULL;
    }
}
