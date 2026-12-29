/* score 200 - the order of two loads at the start */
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

typedef struct {
    u32 bit : 1;
    u32 rest : 31;
} Bit;

#define TIME_MAX 0x66FF2E2
#define copy(to, from, size) (*(s32(**)(void *, void *, s32)) memcpySlot)(to, from, size)

extern s16 gMsgBuiltinPending;
extern s32 gFieldProgramArg;
extern void FieldMapRequest(s32, s32);
extern s32 EvtScnrFlagGet(s32);

/* puts back the state of the game from a save file */
void SaveGameApply(SaveFile *file) {
    SaveData *data = gSaveData;
    struct {
        f32 x, y, z;
    } pos;
    s32 on;
    Bit *bits;
    s32 i;

    data->time = file->time;
    if (data->time > TIME_MAX) {
        data->time = TIME_MAX;
    }
    gMsgBuiltinPending = file->chapter;
    pos.x = file->pos[0];
    pos.y = file->pos[1];
    pos.z = file->pos[2];
    data->options = file->options;
    data->unk4 = file->unk40;
    data->unk8 = file->unk44;
    bits = (Bit *) *(s32 *) 0x10400C;
    data->unkC = file->unk48;
    data->unk10 = file->unk4C;
    data->unk14 = file->unk50;
    data->unk18 = file->unk54;
    data->unk1C = file->unk58;
    on = data->options & 2;
    bits->bit = on != 0;
    camField.pitch = file->pitch;
    camField.yaw = file->yaw;
    camField.roll = file->roll;
    data->unk660 = file->unk78;
    data->unk664 = file->unk7C;
    data->unk23 = file->unk82;
    if (*(s8 *) &file->rows[0] == 0) {
        for (i = 0; i < 7; i++) {
            gMembers[i] = file->members[i];
            gMemberSkillTable[i] = file->rows[i];
        }
    } else {
        for (i = 0; i < 7; i++) {
            gMembers[i] = file->members[i];
            gMemberSkillTable[i + 1] = file->rows[i];
        }
    }
    for (i = 0; i < 11; i++) {
        gSkillBookTable[i] = file->sets[i];
    }
    for (i = 0; i < 10; i++) {
        gSetSkillBookTable[i] = file->skills[i];
    }
    data->unk668 = file->unkE70;
    data->unk65C = file->unkE6C;
    copy(data->items, file->items, 0x400);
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
