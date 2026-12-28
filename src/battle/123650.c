#include "common.h"
#include "battle.h"

typedef struct {
    u32 flags;
    f32 value;
    f32 step;
    f32 floor;
} Fade16D720;

extern Fade16D720 D_0016D720;
extern f32 D_00164B5C;
extern f32 D_00165C80;
extern s32 D_0016189C;
extern void func_0012BD28(f32);

/* Steps a fade between a floor and full. */
void func_00123650(void) {
    if (D_0016D720.step != 0.0f) {
        D_0016D720.value += D_0016D720.step;
        if (D_0016D720.value >= 1.0f) {
            D_0016D720.value = 1.0f;
            D_0016D720.step = 0.0f;
        } else if (D_0016D720.value <= D_0016D720.floor) {
            D_0016D720.value = D_0016D720.floor;
            D_0016D720.step = 0.0f;
        }
        D_00164B5C = D_0016D720.value * 0.6f + 0.4f;
        if (!(D_0016D720.flags & 0x10)) {
            func_0012BD28(D_0016D720.value * 0.65f + 0.35f);
            D_00165C80 = D_0016D720.value;
            D_0016189C = 2;
        }
    }
}
