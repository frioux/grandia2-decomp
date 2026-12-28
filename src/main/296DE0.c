/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern volatile s32 D_003F9F50;
extern volatile s32 D_003F9F54;
extern volatile s32 D_003F9F58;
extern s32 D_01147500[];
extern sceSifClientData D_01147920;
extern s32 D_01147AE0;
s32 func_00295EB8(s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);

s32 func_00296DE0(s32 arg0, s32 *status) {
    s32 r;
    s32 *p;

    if (func_00295EB8(0x1A) == 0) {
        return -1;
    }
    p = &D_01147AE0;
    *p = arg0;
    sceSifWriteBackDCache(p, 4);
    if (sceSifCallRpc(&D_01147920, 5, 0, p, 4, D_01147500, 8, NULL, NULL) < 0) {
        SignalSema(D_003F9F54);
        return -1;
    }
    if (status != NULL) {
        *status = *(s32 *)UNCACHED(&D_01147500[1]);
    }
    r = *(s32 *)UNCACHED(D_01147500);
    SignalSema(D_003F9F54);
    return r;
}
