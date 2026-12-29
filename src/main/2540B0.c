#include "common.h"

extern s32 mcScreenStep, mcScreenState, D_002E66D8;
extern u8 D_002E653C[];
typedef struct {
    s32 port;
    char path[0x20];
    char name[0x20];
    void *data;
    u32 size;
    u8 pad4C[0x14];
    s32 result;
} SaveWork;
extern SaveWork mcWork;
extern s32 sceMcGetInfo(s32, s32, u8 *, u8 *, u8 *);
extern s32 sceMcSync(s32, s32 *, s32 *);

s32 mcSaveGetCardInfo(s32 port) {
    s32 r;
    s32 cmd, result;

    switch (mcScreenStep) {
    case 0:
        mcWork.result = 0;
        r = sceMcGetInfo(port, 0, D_002E653C + port * 0x20, D_002E653C + port * 0x20 + 4, D_002E653C + port * 0x20 + 8);
        if (r == 0) {
            mcScreenStep++;
        }
        if (r < 0) {
            mcWork.result = -0xFB;
            return -0xFB;
        }
        if (r > 0) {
            mcWork.result = -1;
            return -1;
        }
    case 1:
        r = sceMcSync(1, &cmd, &result);
        if (r != 0) {
            if (r != 1) {
                return 0;
            }
            mcScreenStep = 0;
            mcScreenState++;
            if (result == -2) {
                D_002E66D8 = -0xFD;
                return -0xFD;
            }
        }
    default:
        return 0;
    }
}

extern s32 mcSaveError;
extern s32 mcSavePrevState;
extern char mcIconFileName[];
extern void *mcSaveIconData;
extern s32 mcSaveIconSize;
extern s32 mcSaveProgress;
extern char mcIconSys[];
extern s32 mcSaveMakeDir(void);
extern s32 mcSaveCheckFile(const char *, s32);
extern s32 mcSaveWriteFile(const char *, const void *, s32);
extern s32 mcSaveLoadIcon(const char *, void **, s32 *);
extern s32 mcNotifyComplete(s32, s32, s32, s32);
extern s32 mcNotifyProgress(s32, s32, s32, s32);
extern s32 memFree(void *);

/* Run the steps of saving the game, one call of one of them at a time. */
s32 mcSaveStep(void) {
    mcSavePrevState = mcScreenState;
    switch (mcScreenState) {
        case 1:
            mcSaveIconData = 0;
            mcSaveError = mcSaveMakeDir();
            mcSaveProgress++;
            break;
        case 2:
            mcSaveError = mcSaveCheckFile(STR_003FABF0, 0x3C4);
            if (mcSavePrevState != mcScreenState) {
            if (mcSaveError == 0) {
                mcScreenState = 4;
            }
            mcSaveError = 0;
        }
            mcSaveProgress++;
            break;
        case 3:
            mcSaveError = mcSaveWriteFile(STR_003FABF0, mcIconSys, 0x3C4);
            break;
        case 4:
            mcSaveError = mcSaveCheckFile(mcIconFileName, 0xDF5A);
            if (mcSavePrevState != mcScreenState) {
            if (mcSaveError == 0) {
                mcScreenState = 7;
            }
            mcSaveError = 0;
        }
            mcSaveProgress++;
            break;
        case 5:
            mcSaveError = mcSaveLoadIcon(mcIconFileName, &mcSaveIconData, &mcSaveIconSize);
            break;
        case 6:
            mcSaveError = mcSaveWriteFile(mcIconFileName, mcSaveIconData, mcSaveIconSize);
            if (mcSavePrevState != mcScreenState) {
            memFree(mcSaveIconData);
            mcSaveIconData = 0;
        }
            break;
        case 7:
            mcScreenState = 9;
            mcSaveProgress += 3;
            break;
        case 9:
            mcSaveError = mcSaveWriteFile(mcWork.name, mcWork.data, mcWork.size);
            mcSaveProgress++;
            break;
        case 10:
            mcSaveError = mcSaveGetCardInfo(mcWork.port);
            mcSaveProgress++;
            break;
        case 11:
            mcScreenState = 0;
            mcNotifyComplete(mcWork.port, 1, 0, 0);
            mcNotifyComplete(mcWork.port, 0xC, 0, mcWork.size >> 9);
            break;
    }
    mcNotifyProgress(mcWork.port, 0xC, mcSaveProgress, (mcWork.size / 300) + 0x35);
    if (mcSaveError != 0) {
        if (mcSaveIconData != 0) {
            memFree(mcSaveIconData);
        }
        mcNotifyComplete(mcWork.port, 0xC, mcSaveError, 0);
        mcScreenState = 0;
    }
    return mcSaveError;
}
