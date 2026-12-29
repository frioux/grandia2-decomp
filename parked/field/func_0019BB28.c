/* PARKED at score 265: register allocation and instruction order differ. */
#include "common.h"

f32 fabsf(f32);

/* One event of a motion's timeline. */
typedef struct {
    u16 frame; /* 0xFFFF ends the list */
    u8 flags;
    u8 side;
    u8 sound;
    u8 pad5;
} MotionEvent;

void ChrModelSetPartVisible(s32 target, u8 sound, s32 on);

void MotionPartEventsRun(MotionEvent *event, s32 left, s32 right, f32 frame) {
    for (; event->frame != 0xFFFF; event++) {
        u8 side = event->side;

        if ((fabsf(((s16) event->frame) - frame) < 0.01f) && (!(event->flags & 0xFE))) {
            ChrModelSetPartVisible((side == 0) ? (left) : (right), event->sound, (~event->flags) & 1);
        }
        if ((frame + 1.0f) < ((s16) event->frame)) {
            break;
        }
    }
}
