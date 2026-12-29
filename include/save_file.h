#ifndef SAVE_FILE_H
#define SAVE_FILE_H

#include "field_member.h"
#include "field_save.h"
#include "field_skill.h"

#define SAVE_NAME_SIZE 14

/* what a save file holds */
typedef struct {
    u8 name[SAVE_NAME_SIZE]; /* the game's, here and at the end */
    u16 check;
    s32 playFrames;
    u8 place[0x20];
    u16 music;       /* the sound playing on the first channel */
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
    MemberSkillSet skills[7];
    SkillBook books[11];
    BookSkillSet setBooks[10];
    u8 pad82C[8];
    s8 itemCount[0x400];
    u8 vars[0x100];
    u8 systemFlags[0x20];
    u8 mapVars32[0x20];
    u8 mapVars16[0x10];
    u8 saveFlags[0xA0];
    u8 varArea32[0x20];
    u8 varArea8[8];
    u8 varArea63C[0x10];
    u8 varArea64C[0x10];
    f32 gauge;
    u8 compassZone;
    u8 icon;         /* the character on the card file's icon */
    u8 padE72[2];
    u8 nameCopy[SAVE_NAME_SIZE];
    u16 checkCopy;
} SaveFile;

/* the save the field starts from, when gFieldProgramArg has bit 0 */
extern SaveFile *gFieldArgData;

extern u16 *gSaveMapNumber;

#define SAVE_FRAMES_MAX 0x66FF2E2 /* 999 hours, 59 minutes and 59 seconds */

#endif
