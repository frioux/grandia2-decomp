#include "common.h"

typedef struct {
    s32 port;
    u8 unk4[0x5C];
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
