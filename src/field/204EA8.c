#include "common.h"
#include "slots.h"
#include "field_camera.h"

/* these are copied as they stand; other files know their members */
typedef struct {
    s32 words[27];
} SaveMember;

typedef struct {
    s32 words[18];
} SaveSet;

typedef struct {
    s32 words[6];
} SaveRow;

/* what a save file holds */
typedef struct {
    u8 name[14];
    u16 check;
    s32 time;
    u8 place[0x20];
    u16 chapter;
    u8 pad36[0xA];
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    u16 options;
    u8 pad5E[2];
    f32 pos[3];
    s32 pitch;
    s32 yaw;
    s32 roll;
    s32 unk78;
    s32 unk7C;
    u8 pad80[2];
    u8 unk82;
    u8 pad83[5];
    SaveMember members[7];
    SaveRow rows[7];
    SaveSet sets[11];
    SaveRow skills[10];
    u8 pad82C[8];
    u8 items[0x400];
    u8 vars[0x100];
    u8 flagsD34[0x20];
    u8 flagsD54[0x20];
    u8 flagsD74[0x10];
    u8 flagsD84[0xA0];
    u8 flagsE24[0x20];
    u8 flagsE44[8];
    u8 flagsE4C[0x10];
    u8 flagsE5C[0x10];
    f32 unkE6C;
    u8 unkE70;
    u8 padE71[3];
    u8 nameCopy[14];
    u16 checkCopy;
} SaveFile;

/* the state of the game that goes in it */
typedef struct {
    s32 time;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u16 options;
    u8 unk22;
    u8 unk23;
    u8 items[0x400];
    u8 vars[0x100];
    u8 flags524[0x20];
    u8 flags544[0x20];
    u8 flags564[0x10];
    u8 flags574[0xA0];
    u8 flags614[0x20];
    u8 flags634[8];
    u8 flags63C[0x10];
    u8 flags64C[0x10];
    f32 unk65C;
    s32 unk660;
    s32 unk664;
    u8 unk668;
} SaveData;

extern SaveData *gSaveData;
extern SaveMember *gMembers;
extern SaveSet *gSkillBookTable;
extern SaveRow *gSetSkillBookTable;
extern SaveRow *gMemberSkillTable;
extern u16 *gSaveMapNumber;
extern u8 gDebugEnabled;

#define TIME_MAX 0x66FF2E2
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
    SaveData *data = gSaveData;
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
    file->time = data->time + PlayTimeSessionSeconds() * 30;
    if (file->time > TIME_MAX) {
        file->time = TIME_MAX;
    }
    MsgTextCopy(0xE000, file->place, 0);
    file->chapter = gMsgChannels[0].sound;
    file->options = data->options;
    file->unk40 = data->unk4;
    file->unk44 = data->unk8;
    file->unk48 = data->unkC;
    file->unk4C = data->unk10;
    file->unk50 = data->unk14;
    file->unk54 = data->unk18;
    file->unk58 = data->unk1C;
    pos = PartyLeaderGetPosition();
    file->pos[0] = pos[0];
    file->pos[1] = pos[1];
    file->pos[2] = pos[2];
    file->pitch = camField.pitch;
    file->yaw = camField.yaw;
    file->roll = camField.roll;
    file->unk78 = data->unk660;
    file->unk7C = data->unk664;
    file->unk82 = data->unk23;
    for (i = 0; i < 7; i++) {
        file->members[i] = gMembers[i];
        file->rows[i] = gMemberSkillTable[i + 1];
    }
    for (i = 0; i < 11; i++) {
        file->sets[i] = gSkillBookTable[i];
    }
    for (i = 0; i < 10; i++) {
        file->skills[i] = gSetSkillBookTable[i];
    }
    file->unkE6C = data->unk65C;
    file->unkE70 = data->unk668;
    EvtScnrFlagSet(0x8C8, gDebugEnabled);
    copy(file->items, data->items, 0x400);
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
