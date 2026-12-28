#include "common.h"

typedef struct {
    s32 port;
    char path[0x5C];
    s32 result;
} McWork;

extern s32 sceMcSync(s32, s32 *, s32 *);
extern s32 sceMcChdir(s32, s32, const char *, char *);
extern s32 sceMcMkdir(s32, s32, const char *);
extern s32 D_002E6520;
extern s32 D_002E6524;
extern McWork D_002E6678;

/* Make the save directory, a step per call. */
s32 func_002538F0(void) {
    s32 state[2];
    s32 r;
    McWork *work = &D_002E6678;
    s32 port = D_002E6678.port;

    switch (D_002E6524) {
    case 0:
        r = sceMcChdir(port, 0, work->path, 0);
        if (r < 0) {
            return -0xFB;
        }
        if (r != 0) {
            return -1;
        }
        D_002E6524++;
    case 1:
        if (sceMcSync(1, &state[0], &state[1]) == 0) {
            break;
        }
        if (state[1] == -2) {
            return D_002E6678.result = -0xFD;
        }
        if (state[1] < -0xA) {
            return D_002E6678.result = -0xFF;
        }
        if (state[1] == -4) {
            r = sceMcMkdir(port, 0, D_002E6678.path);
            if (r < 0) {
                D_002E6678.result = -0xFB;
                return -0xFB;
            }
            if (r != 0) {
                D_002E6678.result = -1;
                return -1;
            }
            D_002E6524++;
        } else if (state[1] == 0) {
            D_002E6524 = 0;
            D_002E6520++;
            return 0;
        } else if (state[1] < 0) {
            return D_002E6678.result = -0xFB;
        }
    case 2:
        if (sceMcSync(1, &state[0], &state[1]) == 0) {
            break;
        }
        if (state[1] == -2) {
            return D_002E6678.result = -0xFD;
        }
        if (state[1] == -4) {
            return D_002E6678.result = -0xFB;
        }
        if (state[1] == -3) {
            return D_002E6678.result = -0xFB;
        }
        if (state[1] < -0xA) {
            return D_002E6678.result = -0xFF;
        }
        if (state[1] < 0) {
            return D_002E6678.result = -0xFB;
        }
        D_002E6524 = 0;
        break;
    }
    return 0;
}
