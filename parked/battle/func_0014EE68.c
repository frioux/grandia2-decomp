/* Parked: score 1200. Plays an object's two motions; the set-up stores are ordered differently. */
#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0;
    u32 frames;
} Motion14EE68;

typedef struct {
    u8 pad0[0x40];
    Motion14EE68 *first;
    Motion14EE68 *second;
    u8 pad48[0x30];
    s32 first_speed;
    s32 second_speed;
} Motions14EE68;

typedef struct {
    u8 pad0[0x28];
    s32 loop;
    u8 pad2C[4];
    s32 speed;
    Motion14EE68 *motion;
    f32 frame;
    u8 pad3C[4];
    f32 previous;
    f32 last;
    u8 pad48[8];
    s32 held;
    s32 step;
    u8 pad58[0xC8];
    Motions14EE68 *motions;
} Object14EE68;

extern s32 BtlUnitTurnToTarget(Object14EE68 *);
extern void BtlCmdMenuOpen(Object14EE68 *);

static inline void Start14EE68(Object14EE68 *object, Motion14EE68 *motion, s32 speed) {
    object->frame = 0.0f;
    object->motion = motion;
    object->loop = speed;
    object->previous = 0.0f;
    object->last = (f32)motion->frames - 1.0f;
    object->speed = speed;
}

/* Plays an object's first motion, then its second. */
void BtlChrStateCommand(Object14EE68 *object) {
    Motions14EE68 *motions = object->motions;

    if (object->held != 0) {
        return;
    }
    BtlUnitTurnToTarget(object);
    if (object->step == 0) {
        BtlCmdMenuOpen(object);
        object->step++;
        Start14EE68(object, motions->first, motions->first_speed);
        object->loop = 0;
    } else if (object->frame == object->previous) {
        if (object->motion == motions->first) {
            Start14EE68(object, motions->second, motions->second_speed);
        }
    }
}
