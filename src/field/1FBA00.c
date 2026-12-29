#include "common.h"
#include "slots.h"

extern void FieldVSyncInstall(void);
extern s32 FieldGdFsRead(s32, s32, void *);
extern s32 FieldGdFsOpen(char *, s32);
extern char gFieldRunProgramFileName[];
extern s32 gFieldProgramDir;
extern u8 *gBattleParams;
extern s8 gFieldExit;
extern s8 gFieldNextProgram;

static inline void ClearTo(s32 *word, s32 *end) {
    while (word < end) {
        *word++ = 0;
    }
}

/* loads a program to 0x108000, runs it with the battle's parameters and goes
   to the title program when its answer says so */
s32 FieldRunProgram(s32 arg0) {
    u32 (*program)(s32, u8 *) = (u32 (*)(s32, u8 *)) 0x108000;
    s32 info[2];
    s32 file = FieldGdFsOpen(gFieldRunProgramFileName, gFieldProgramDir);
    u32 result;

    if (file != 0) {
        gdFsGetFileSize(file, &info[0]);
        gdFsGetFileSctSize(file, &info[1]);
        FieldGdFsRead(file, info[1], (void *) 0x108000);
        gdFsClose(file);
        ClearTo((s32 *) ((info[1] << 11) + (s32) program), (s32 *) 0x178000);
        FlushCache(0);
        FlushCache(2);
        result = program(arg0 | 0x8000, gBattleParams);
        FieldVSyncInstall();
        switch ((result >> 16) & 0xFFF) {
        case 0:
            break;
        case 1:
        case 2:
            gFieldExit = 1;
            gFieldNextProgram = 3;
            break;
        }
    }
}
