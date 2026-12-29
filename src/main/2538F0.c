#include "common.h"

typedef struct {
    s32 port;
    char path[0x5C];
    s32 result;
} McWork;

extern s32 sceMcSync(s32, s32 *, s32 *);
extern s32 sceMcChdir(s32, s32, const char *, char *);
extern s32 sceMcMkdir(s32, s32, const char *);
extern s32 mcScreenState;
extern s32 mcScreenStep;
extern McWork mcWork;

/* Make the save directory, a step per call. */
s32 mcSaveMakeDir(void) {
    s32 state[2];
    s32 r;
    McWork *work = &mcWork;
    s32 port = mcWork.port;

    switch (mcScreenStep) {
    case 0:
        r = sceMcChdir(port, 0, work->path, 0);
        if (r < 0) {
            return -0xFB;
        }
        if (r != 0) {
            return -1;
        }
        mcScreenStep++;
    case 1:
        if (sceMcSync(1, &state[0], &state[1]) == 0) {
            break;
        }
        if (state[1] == -2) {
            return mcWork.result = -0xFD;
        }
        if (state[1] < -0xA) {
            return mcWork.result = -0xFF;
        }
        if (state[1] == -4) {
            r = sceMcMkdir(port, 0, mcWork.path);
            if (r < 0) {
                mcWork.result = -0xFB;
                return -0xFB;
            }
            if (r != 0) {
                mcWork.result = -1;
                return -1;
            }
            mcScreenStep++;
        } else if (state[1] == 0) {
            mcScreenStep = 0;
            mcScreenState++;
            return 0;
        } else if (state[1] < 0) {
            return mcWork.result = -0xFB;
        }
    case 2:
        if (sceMcSync(1, &state[0], &state[1]) == 0) {
            break;
        }
        if (state[1] == -2) {
            return mcWork.result = -0xFD;
        }
        if (state[1] == -4) {
            return mcWork.result = -0xFB;
        }
        if (state[1] == -3) {
            return mcWork.result = -0xFB;
        }
        if (state[1] < -0xA) {
            return mcWork.result = -0xFF;
        }
        if (state[1] < 0) {
            return mcWork.result = -0xFB;
        }
        mcScreenStep = 0;
        break;
    }
    return 0;
}
