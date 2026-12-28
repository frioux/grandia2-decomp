/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 D_003F9F40;
extern s32 D_003F9F54;
extern s32 D_01147500[];
extern sceSifClientData D_01147920;
s32 func_00295EB8(s32);
void printf(const char *, ...);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void SignalSema(s32);
extern char D_00400480[];

s32 func_00296658(void) {
    s32 r;

    if (func_00295EB8(2) == 0) {
        return -1;
    }
    if (sceSifCallRpc(&D_01147920, 0xC, 0, NULL, 0, D_01147500, 4, NULL, NULL) < 0) {
        SignalSema(D_003F9F54);
        return -1;
    }
    r = *(s32 *)UNCACHED(D_01147500);
    SignalSema(D_003F9F54);
    if (D_003F9F40 >= 2) {
        printf(D_00400480);
    }
    return r;
}
