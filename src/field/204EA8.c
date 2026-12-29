#include "common.h"
#include "slots.h"
#include "field_camera.h"
#include "save_file.h"

#define copy(to, from, size) ((s32 (*)(void *, void *, s32)) * (s32 *) memcpySlot)(to, from, size)

extern char gSaveGameName[];
typedef struct {
    s32 handle;
    s32 sound;
    s32 unk8;
} MsgChannel;
extern MsgChannel gMsgChannels[11];
extern u16 gFieldMap;
extern s32 PlayTimeSessionSeconds(void);
extern s32 MsgTextCopy(s32, u8 *, s32);
extern f32 *PartyLeaderGetPosition(void);
extern void EvtScnrFlagSet(s32, s32);

/* fills in a save file from the state of the game */
void SaveGameBuild(SaveFile *file) {
    SaveStatus *data = gSaveData;
    f32 *pos;
    u32 i;
    s32 unused[16];
    u8 c;

    for (i = 0; i < sizeof(SaveFile); i++) {
        ((u8 *) file)[i] = 0;
    }
    for (i = 0; i < 14; i++) {
        c = gSaveGameName[i];
        file->name[i] = c;
        file->nameCopy[i] = c;
    }
    file->checkCopy = file->check = 0;
    *gSaveMapNumber = gFieldMap;
    file->playFrames = data->playFrames + PlayTimeSessionSeconds() * 30;
    if (file->playFrames > SAVE_FRAMES_MAX) {
        file->playFrames = SAVE_FRAMES_MAX;
    }
    MsgTextCopy(0xE000, file->place, 0);
    file->chapter = gMsgChannels[0].sound;
    file->options = data->options;
    file->gold = data->gold;
    file->skillPoints = data->skillPoints;
    file->magicPoints = data->magicPoints;
    file->encounters = data->encounters;
    file->escapes = data->escapes;
    file->defeats = data->defeats;
    file->continues = data->continues;
    pos = PartyLeaderGetPosition();
    file->pos[0] = pos[0];
    file->pos[1] = pos[1];
    file->pos[2] = pos[2];
    file->pitch = camField.pitch;
    file->yaw = camField.yaw;
    file->roll = camField.roll;
    file->screenX = data->screenX;
    file->screenY = data->screenY;
    file->ai = data->ai;
    for (i = 0; i < 7; i++) {
        file->members[i] = gMembers[i];
        file->skills[i] = gMemberSkillTable[i + 1];
    }
    for (i = 0; i < 11; i++) {
        file->books[i] = gSkillBookTable[i];
    }
    for (i = 0; i < 10; i++) {
        file->setBooks[i] = gSetSkillBookTable[i];
    }
    file->unk65C = data->unk65C;
    file->unk668 = data->unk668;
    EvtScnrFlagSet(0x8C8, gDebugEnabled);
    copy(file->itemCount, data->itemCount, 0x400);
    copy(file->vars, data->vars, 0x100);
    copy(file->flagsD34, data->flags524, 0x20);
    copy(file->flagsD54, data->flags544, 0x20);
    copy(file->flagsD74, data->flags564, 0x10);
    copy(file->flagsD84, data->flags574, 0xA0);
    copy(file->flagsE24, data->flags614, 0x20);
    copy(file->flagsE44, data->flags634, 8);
    copy(file->flagsE4C, data->flags63C, 0x10);
    copy(file->flagsE5C, data->flags64C, 0x10);
    NO_TAIL_CALL();
}
