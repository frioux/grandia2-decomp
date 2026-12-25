/* near: the disc places the first switch's cases after the second block. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    f32 x;
    f32 y;
} Vec2;

typedef struct {
    u8 pad0[0x10];
    Vec angles;
    Vec2 unk1C;
    u8 pad24[4];
    Vec position;
    u8 pad34[8];
    Vec2 unk3C;
} Camera;

typedef struct {
    s16 kind;
    s16 frame; /* 0: add to it, 1..4: set it in one of four frames */
    s16 unk4;
    u8 pad6[0x2A];
    Vec offset;
} Change;

typedef struct {
    u8 pad0[2];
    s16 sign;
    u8 pad4[0x1C];
    Change change;
} Command;

extern Camera *func_0021A488(s16);
extern void func_001F1F00(Command *, Vec *);
extern void func_001F36E0(Vec *, Vec *);
extern void func_001F3990(Vec *, Vec *);

void func_001F00A0(Command *command) {
    Change *change = &command->change;
    Camera *camera = func_0021A488(change->unk4);
    Vec value;
    Vec angles;
    Vec polar;

    if (change->frame != 0) {
        if (change->frame >= 0) {
            if (change->frame < 5) {
                func_001F1F00(command, &value);
                switch (command->change.kind) {
                case 0:
                    camera->position.x = value.x;
                    camera->position.y = value.y;
                    camera->position.z = value.z;
                    break;
                case 1:
                    camera->unk1C.x = value.x;
                    camera->unk1C.y = value.y;
                    break;
                case 2:
                    camera->unk3C.x = value.x;
                    camera->unk3C.y = value.y;
                    break;
                case 3:
                    func_001F3990(&value, &angles);
                    camera->angles.x = angles.x;
                    camera->angles.y = angles.y;
                    camera->angles.z = angles.z;
                    break;
                }
            }
        }
    } else {
        if (command->sign == 4) {
            value.x = change->offset.x;
            value.y = change->offset.y;
            value.z = change->offset.z;
        } else {
            value.x = -change->offset.x;
            value.y = -change->offset.y;
            value.z = -change->offset.z;
        }
        switch (change->kind) {
        case 0:
            camera->position.x += value.x;
            camera->position.y += value.y;
            camera->position.z += value.z;
            break;
        case 1:
            camera->unk1C.x += value.x;
            camera->unk1C.y += value.y;
            break;
        case 2:
            camera->unk3C.x += value.x;
            camera->unk3C.y += value.y;
            break;
        case 3:
            angles.x = -camera->angles.x;
            angles.y = -camera->angles.y;
            angles.z = -camera->angles.z;
            func_001F36E0(&angles, &polar);
            polar.x += value.x;
            polar.y += value.y;
            func_001F3990(&polar, &angles);
            camera->angles.x = angles.x;
            camera->angles.y = angles.y;
            camera->angles.z = angles.z;
            break;
        }
    }
}
