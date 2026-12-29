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

extern Camera *FldPointLightGet(s16);
extern void OccInterpVec(Command *, Vec *);
extern void OccRotToVecStub(Vec *, Vec *);
extern void OccVecToRotStub(Vec *, Vec *);

/* Moves or places part of a camera, as a script command says. */
void OccLightUpdate(Command *command) {
    Change *change = &command->change;
    Camera *camera = FldPointLightGet(change->unk4);
    Vec value;
    Vec angles;
    Vec polar;

    switch (change->frame) {
    case 0:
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
            OccRotToVecStub(&angles, &polar);
            polar.x += value.x;
            polar.y += value.y;
            OccVecToRotStub(&polar, &angles);
            camera->angles.x = angles.x;
            camera->angles.y = angles.y;
            camera->angles.z = angles.z;
            break;
        }
        break;
    case 1 ... 4:
        OccInterpVec(command, &value);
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
            OccVecToRotStub(&value, &angles);
            camera->angles.x = angles.x;
            camera->angles.y = angles.y;
            camera->angles.z = angles.z;
            break;
        }
        break;
    }
}
