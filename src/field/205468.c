#include "common.h"
#include "slots.h"
#include "sys_vars.h"
#include "field_camera.h"
#include "save_file.h"

#define copy(to, from, size) (*(s32(**)(void *, void *, s32)) memcpySlot)(to, from, size)

extern s16 gMsgBuiltinPending;
extern s32 gFieldProgramArg;
extern void FieldMapRequest(s32, s32);
extern s32 EvtScnrFlagGet(s32);

/* puts back the state of the game from a save file */
void SaveGameApply(SaveFile *file) {
    SaveStatus *data = gSaveData;
    struct {
        f32 x, y, z;
    } pos;
    s32 on;
    s32 *flags;
    s32 i;

    data->playFrames = file->playFrames;
    if (data->playFrames > SAVE_FRAMES_MAX) {
        data->playFrames = SAVE_FRAMES_MAX;
    }
    gMsgBuiltinPending = file->chapter;
    pos.x = file->pos[0];
    pos.y = file->pos[1];
    pos.z = file->pos[2];
    data->options = file->options;
    data->gold = file->gold;
    data->skillPoints = file->skillPoints;
    data->magicPoints = file->magicPoints;
    data->encounters = file->encounters;
    data->escapes = file->escapes;
    data->defeats = file->defeats;
    data->continues = file->continues;
    flags = &sysOptionFlags;
    on = data->options & 2;
    *flags = (*flags & ~1) | (on != 0);
    camField.pitch = file->pitch;
    camField.yaw = file->yaw;
    camField.roll = file->roll;
    data->screenX = file->screenX;
    data->screenY = file->screenY;
    data->ai = file->ai;
    if (*(s8 *) &file->skills[0] == 0) {
        for (i = 0; i < 7; i++) {
            gMembers[i] = file->members[i];
            gMemberSkillTable[i] = file->skills[i];
        }
    } else {
        for (i = 0; i < 7; i++) {
            gMembers[i] = file->members[i];
            gMemberSkillTable[i + 1] = file->skills[i];
        }
    }
    for (i = 0; i < 11; i++) {
        gSkillBookTable[i] = file->books[i];
    }
    for (i = 0; i < 10; i++) {
        gSetSkillBookTable[i] = file->setBooks[i];
    }
    data->unk668 = file->unk668;
    data->unk65C = file->unk65C;
    copy(data->itemCount, file->itemCount, 0x400);
    copy(data->vars, file->vars, 0x100);
    copy(data->flags524, file->flagsD34, 0x20);
    copy(data->flags544, file->flagsD54, 0x20);
    copy(data->flags564, file->flagsD74, 0x10);
    copy(data->flags574, file->flagsD84, 0xA0);
    copy(data->flags614, file->flagsE24, 0x20);
    copy(data->flags634, file->flagsE44, 8);
    copy(data->flags63C, file->flagsE4C, 0x10);
    copy(data->flags64C, file->flagsE5C, 0x10);
    if (!(gFieldProgramArg & 1)) {
        FieldMapRequest(*gSaveMapNumber, -1);
    }
    gDebugEnabled = EvtScnrFlagGet(0x8C8);
}
