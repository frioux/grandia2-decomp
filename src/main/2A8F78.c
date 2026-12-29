/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceSifIopHeapBindState;

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern u8 D_114C700[];
extern s32 D_114C740;
extern s32 D_114C7C0;

s32 func_002A8F78(s32 value) {
    if (_sceSifIopHeapBindState < 0) {
        return 0;
    }
    D_114C7C0 = value;
    if (sceSifCallRpc(D_114C700, 2, 0, &D_114C7C0, 4, &D_114C740, 4, NULL, NULL) < 0) {
        return -1;
    }
    return D_114C740;
}

typedef struct {
    s32 mode;
    char name[0xFC];
} PathArgs;

extern s32 _sceSifIopHeapBindState;
extern PathArgs D_0114C800;
extern u8 D_0114C700[];
extern s32 D_0114C740[];
extern s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 func_002A8FF0(const char *name, s32 mode) {
    s32 i;

    if (_sceSifIopHeapBindState < 0) {
        return 0;
    }
    for (i = 0; i < 0xFC; i++) {
        if ((D_0114C800.name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 0xFC) {
        D_0114C800.name[0xFB] = 0;
        i = 0xFB;
    }
    D_0114C800.mode = mode;
    D_0114C800.name[0xFB] = 0;
    if (sceSifCallRpc(D_0114C700, 3, 0, &D_0114C800, i + 5, D_0114C740, 4, 0, 0) < 0) {
        return -1;
    }
    return D_0114C740[0];
}
