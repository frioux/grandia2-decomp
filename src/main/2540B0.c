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

s32 func_002540B0(s32 port) {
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

extern s32 D_002E6658;
extern s32 D_002E665C;
extern char D_002E6650[];
extern void *D_0040A280;
extern s32 D_0040A284;
extern s32 D_0040A294;
extern char D_0040A308[];
extern s32 func_002538F0(void);
extern s32 func_00253AD8(const char *, s32);
extern s32 func_00253C40(const char *, const void *, s32);
extern s32 func_00253ED0(const char *, void **, s32 *);
extern s32 func_00254C20(s32, s32, s32, s32);
extern s32 func_00254C58(s32, s32, s32, s32);
extern s32 memFree(void *);

/* Run the steps of saving the game, one call of one of them at a time. */
s32 func_002541C0(void) {
    D_002E665C = mcScreenState;
    switch (mcScreenState) {
        case 1:
            D_0040A280 = 0;
            D_002E6658 = func_002538F0();
            D_0040A294++;
            break;
        case 2:
            D_002E6658 = func_00253AD8(STR_003FABF0, 0x3C4);
            if (D_002E665C != mcScreenState) {
            if (D_002E6658 == 0) {
                mcScreenState = 4;
            }
            D_002E6658 = 0;
        }
            D_0040A294++;
            break;
        case 3:
            D_002E6658 = func_00253C40(STR_003FABF0, D_0040A308, 0x3C4);
            break;
        case 4:
            D_002E6658 = func_00253AD8(D_002E6650, 0xDF5A);
            if (D_002E665C != mcScreenState) {
            if (D_002E6658 == 0) {
                mcScreenState = 7;
            }
            D_002E6658 = 0;
        }
            D_0040A294++;
            break;
        case 5:
            D_002E6658 = func_00253ED0(D_002E6650, &D_0040A280, &D_0040A284);
            break;
        case 6:
            D_002E6658 = func_00253C40(D_002E6650, D_0040A280, D_0040A284);
            if (D_002E665C != mcScreenState) {
            memFree(D_0040A280);
            D_0040A280 = 0;
        }
            break;
        case 7:
            mcScreenState = 9;
            D_0040A294 += 3;
            break;
        case 9:
            D_002E6658 = func_00253C40(mcWork.name, mcWork.data, mcWork.size);
            D_0040A294++;
            break;
        case 10:
            D_002E6658 = func_002540B0(mcWork.port);
            D_0040A294++;
            break;
        case 11:
            mcScreenState = 0;
            func_00254C20(mcWork.port, 1, 0, 0);
            func_00254C20(mcWork.port, 0xC, 0, mcWork.size >> 9);
            break;
    }
    func_00254C58(mcWork.port, 0xC, D_0040A294, (mcWork.size / 300) + 0x35);
    if (D_002E6658 != 0) {
        if (D_0040A280 != 0) {
            memFree(D_0040A280);
        }
        func_00254C20(mcWork.port, 0xC, D_002E6658, 0);
        mcScreenState = 0;
    }
    return D_002E6658;
}
