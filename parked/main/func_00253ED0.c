/* score 210: the saved registers of the buffer and size arguments are swapped. */
#include "common.h"

typedef struct {
    s32 port;
    char path[0x54];
    s32 fd;
    void *file;
    s32 result;
} McWork;

extern s32 D_002E6520;
extern s32 D_002E6524;
extern McWork D_002E6678;
extern char D_003FABE8[];
extern void func_00251E60(const char *);
extern void *func_00251EA8(const char *, s32);
extern void func_00254F70(void *, s32 *);
extern s32 func_00254F88(void *);
extern s32 func_002556F0(void *, s32, void *);
extern void func_00254D90(void *);
extern void *func_0025F090(s32);
extern void EffSpawnModelEffects(void *);

/* Read a whole file into a new buffer, a step per call. */
s32 func_00253ED0(const char *name, void **buffer, s32 *size) {
    s32 sectors;
    s32 r = 0;
    s32 status;

    switch (D_002E6524) {
    case 0:
        D_002E6678.result = 0;
        func_00251E60(D_003FABE8);
        D_002E6678.file = func_00251EA8(name, 0);
        if (D_002E6678.file == 0) {
            return D_002E6678.result = -0xF8;
        }
        func_00254F70(D_002E6678.file, size);
        sectors = (*size + 0x7FF) >> 11;
        *buffer = func_0025F090((*size + 0x7FF) / 0x800 << 11);
        if (*buffer == 0) {
            goto fail;
        }
        D_002E6524++;
    case 1:
        status = func_002556F0(D_002E6678.file, sectors, *buffer);
        if (status <= 0) {
        fail:
            func_00254D90(D_002E6678.file);
            EffSpawnModelEffects(*buffer);
            *buffer = 0;
            D_002E6678.result = -0xF8;
            return -0xF8;
        }
        D_002E6524++;
    case 2:
        r = func_00254F88(D_002E6678.file);
        if (r == 2) {
            r = 0;
        } else {
            if (r == 5) {
                EffSpawnModelEffects(*buffer);
                *buffer = 0;
                D_002E6678.result = -0xF8;
                r = -0xF8;
            } else {
                r = 0;
            }
            func_00254D90(D_002E6678.file);
            D_002E6678.file = 0;
            D_002E6524 = 0;
            D_002E6520++;
        }
        break;
    }
    return r;
}
