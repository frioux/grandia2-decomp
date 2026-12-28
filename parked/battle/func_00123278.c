/* Parked: score 215. The two pointers of the clearing loop are in other registers. */
#include "common.h"

typedef struct {
    u32 flags;
    f32 unk4;
    f32 x;                  /* +0x8 */
    f32 y;
    f32 z;
    f32 unk14;
    u8 pad18[0x10];
    f32 radius;             /* +0x28 */
} Lamp00123278;

typedef struct {
    u8 pad0[0xC];
    u8 area[4];
} Thing00123278;

typedef struct {
    s32 index[3];
} Nearest00123278;

extern Lamp00123278 D_00164B98[];
extern s32 D_0016D74C;
extern Nearest00123278 D_0016D730;
extern f32 D_0016D724;
extern s32 func_00123150(void *, f32 *, f32);
extern void func_00122778(void);

/* Picks the three lights nearest to a thing, when any are lit. */
s32 func_00123278(Thing00123278 *thing) {
//P
    s32 best[3];
    f32 distance[3];
//E
    s32 i;
    s32 j;
    Lamp00123278 *lamp;

    if (D_0016D74C > 0) {
//{
        for (j = 0; j < 3; j++) {
            best[j] = 16;
            distance[j] = 99999.9f;
        }
//|
        for (i = 0; i < 3; i++) {
            best[i] = 16;
            distance[i] = 99999.9f;
        }
//|
        for (j = 0; j < 3; j++) {
            distance[j] = 99999.9f;
            best[j] = 16;
        }
//}
        for (i = 0, lamp = D_00164B98; i < 16; i++, lamp++) {
            if ((lamp->flags & 0x30000) == 0x30000 && lamp->unk4 > 0.0f && lamp->unk14 > 0.0f) {
                if (func_00123150(thing->area, &lamp->x, lamp->radius)) {
                    for (j = 0; j < 3; j++) {
                        if (lamp->y < distance[j]) {
                            if (j < 2) {
                                best[2] = best[1];
                                distance[2] = distance[1];
                            }
                            if (j == 0) {
                                best[1] = best[0];
                                distance[1] = distance[0];
                            }
                            best[j] = i;
                            distance[j] = lamp->y;
                            break;
                        }
                    }
                }
            }
        }
        D_0016D730.index[0] = best[0];
        D_0016D730.index[1] = best[1];
        D_0016D730.index[2] = best[2];
    } else if (D_0016D724 >= 1.0f) {
        return 0;
    }
    if (D_0016D730.index[0] == 16 && D_0016D724 >= 1.0f) {
        return 0;
    }
    func_00122778();
    return 1;
}
