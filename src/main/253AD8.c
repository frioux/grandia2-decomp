#include "common.h"

typedef struct {
    s32 port;
    char path[0x54];
    s32 fd;
    s32 unk5C;
    s32 result;
} McWork;
typedef struct {
    u8 unk0[0x10];
    s32 size;
} McFile;
extern s32 sceMcGetDir(s32, s32, const char *, u32, s32, void *);
extern s32 sceMcSync(s32, s32 *, s32 *);
extern s32 D_002E6520;
extern s32 D_002E6524;
extern McWork D_002E6678;
extern McFile D_0040A2C0;
extern s32 sceMcOpen(s32, s32, const char *, s32);
extern s32 sceMcWrite(s32, const void *, s32);
extern s32 sceMcClose(s32);

s32 func_00253AD8(const char *name, s32 size) {
    s32 state[4];
    s32 r;
    McWork *work = &D_002E6678;
    s32 port = D_002E6678.port;

    switch (D_002E6524) {
    case 0:
        work->result = 0;
        r = sceMcGetDir(port, 0, name, 0, 1, &D_0040A2C0);
        if (r == 0) {
            D_002E6524++;
        }
        if (r < 0) {
            return work->result = -0xFB;
        }
        if (r > 0) {
            return work->result = -1;
        }
    case 1:
        r = sceMcSync(1, &state[0], &state[1]);
        if (r != 0) {
            if (r == 1) {
                D_002E6524 = 0;
                D_002E6520++;
                if (state[1] > 0) {
                    if (size > 0 && D_0040A2C0.size != size) {
                        return D_002E6678.result = -0xFB;
                    }
                } else if (state[1] == -2) {
                    return D_002E6678.result = -0xFD;
                } else if (state[1] < -0xA) {
                    return D_002E6678.result = -0xFF;
                } else if (state[1] <= 0) {
                    return D_002E6678.result = -0xFB;
                } else {
                    return -0xFB;
                }
            } else {
                return -0xFB;
            }
        }
        return 0;
    }
    return 0;
}

/* Write a file of the save, a step per call. */
s32 func_00253C40(const char *name, const void *data, s32 size) {
    s32 cmd;
    s32 result;
    s32 r;
    s32 port = D_002E6678.port;

    switch (D_002E6524) {
    case 0:
        D_002E6678.result = 0;
        r = sceMcOpen(port, 0, name, 0x203);
        if (r == 0) {
            D_002E6524++;
        }
        if (r < 0) {
            return D_002E6678.result = -0xF8;
        }
    case 1:
        if (sceMcSync(1, &cmd, &result) == 0) {
            break;
        }
        if (result == -2) {
            return D_002E6678.result = -0xFD;
        }
        if (result < -0xA) {
            return D_002E6678.result = -0xFF;
        }
        if (result < 0) {
            return D_002E6678.result = -0xF8;
        }
        D_002E6678.fd = result;
        D_002E6524++;
    case 2:
        r = sceMcWrite(D_002E6678.fd, data, size);
        if (r == 0) {
            D_002E6524++;
        }
        if (r < 0) {
            return D_002E6678.result = -0xF8;
        }
    case 3:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
        if (result == -2) {
            D_002E6678.result = -0xFD;
        } else if (result == -3) {
            D_002E6678.result = -0xFC;
        } else if (result == -8) {
            D_002E6678.result = -0xF8;
        } else if (result < -0xA) {
            D_002E6678.result = -0xFF;
        } else if (result < 0) {
            D_002E6678.result = -0xFB;
        }
        D_002E6524++;
        sceMcClose(D_002E6678.fd);
    case 4:
        if (sceMcSync(1, 0, &result) == 0) {
            break;
        }
        if (D_002E6678.result != 0) {
            return D_002E6678.result;
        }
        if (result == -2) {
            return D_002E6678.result = -0xFD;
        }
        if (result < -0xA) {
            return D_002E6678.result = -0xFF;
        }
        if (result < 0) {
            return D_002E6678.result = -0xFB;
        }
        D_002E6678.fd = 0;
        D_002E6524 = 0;
        D_002E6520++;
        break;
    }
    return 0;
}
