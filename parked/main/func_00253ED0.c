/* levers best, score 365. */
#include "common.h"

extern s32 D_002E6524;
extern s32 D_002E6520;

typedef struct  {
    u8 pad[0x5C];
    s32 file;
    s32 error;
} C;
extern C D_002E6678;
extern char D_003FABE8[];
extern void func_00251E60(char *);
extern s32 func_00251EA8(s32, s32);
extern void func_00254F70(s32, s32 *);
extern void *func_0025F090(s32);
extern s32 func_002556F0(s32, s32, void *);
extern void func_00254D90(s32);
extern void func_0025F000(void *);
extern s32 func_00254F88(s32);

s32 func_00253ED0(s32 name, void **buffer, s32 *size) {
    s32 ret = 0;
    u16 sectors;
    s32 r;
    switch (D_002E6524) {
        case 0:
            D_002E6678.error = 0;
            func_00251E60(D_003FABE8);
            D_002E6678.file = func_00251EA8(name, 0);
            if (D_002E6678.file == 0) {
            D_002E6678.error = -0xF8;
            return -0xF8;
        }
            func_00254F70(D_002E6678.file, size);
            sectors = ((*size) + 0x7FF) / 0x800;
            *buffer = func_0025F090((((*size) + 0x7FF) / 0x800) << 11);
            if ((*buffer) == 0) {
            goto fail;
        }
            D_002E6524++;
        case 1:
            r = func_002556F0(D_002E6678.file, sectors, *buffer);
            if (r <= 0) {
            fail:
            func_00254D90(D_002E6678.file);
            func_0025F000(*buffer);
            *buffer = 0;
            D_002E6678.error = -0xF8;
            return -0xF8;
        }
            D_002E6524++;
        case 2:
            ret = func_00254F88(D_002E6678.file);
            if (ret == 2) {
            ret = 0;
        } else {
            if (ret == 5) {
                func_0025F000(*buffer);
                *buffer = 0;
                D_002E6678.error = -0xF8;
                ret = -0xF8;
            } else {
                ret = 0;
            }
            func_00254D90(D_002E6678.file);
            D_002E6678.file = 0;
            D_002E6524 = 0;
            D_002E6520++;
        }
            break;
    }
    return ret;
}
