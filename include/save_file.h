#ifndef SAVE_FILE_H
#define SAVE_FILE_H

#include "field_save.h"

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
    s32 playFrames;
    u8 place[0x20];
    u16 chapter;
    u8 pad36[0xA];
    s32 gold;
    s32 skillPoints;
    s32 magicPoints;
    s32 encounters;
    s32 escapes;
    s32 defeats;
    s32 continues;
    u16 options;
    u8 pad5E[2];
    f32 pos[3];
    s32 pitch;
    s32 yaw;
    s32 roll;
    s32 screenX;
    s32 screenY;
    u8 pad80[2];
    s8 ai;
    u8 pad83[5];
    SaveMember members[7];
    SaveRow skills[7];
    SaveSet books[11];
    SaveRow setBooks[10];
    u8 pad82C[8];
    s8 itemCount[0x400];
    u8 vars[0x100];
    u8 flagsD34[0x20];
    u8 flagsD54[0x20];
    u8 flagsD74[0x10];
    u8 flagsD84[0xA0];
    u8 flagsE24[0x20];
    u8 flagsE44[8];
    u8 flagsE4C[0x10];
    u8 flagsE5C[0x10];
    f32 unk65C;
    u8 unk668;
    u8 padE71[3];
    u8 nameCopy[14];
    u16 checkCopy;
} SaveFile;

extern SaveMember *gMembers;
extern SaveSet *gSkillBookTable;
extern SaveRow *gSetSkillBookTable;
extern SaveRow *gMemberSkillTable;
extern u16 *gSaveMapNumber;
extern u8 gDebugEnabled;

#define SAVE_FRAMES_MAX 0x66FF2E2 /* 999 hours, 59 minutes and 59 seconds */

#endif
