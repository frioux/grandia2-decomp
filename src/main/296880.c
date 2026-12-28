/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    u8 c[16];
} Str16;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 D_003F9F54;
extern s32 D_01147500[];
extern sceSifClientData D_01147920;
s32 func_00295EB8(s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void SignalSema(s32);

s32 func_00296880(Str16 *out, s32 *status) {
    s32 r;

    if (func_00295EB8(5) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&D_01147920, 0x1A, 0, NULL, 0, D_01147500, 0x18, NULL, NULL) < 0) {
        SignalSema(D_003F9F54);
        return 0;
    }
    *out = *(Str16 *)UNCACHED(&D_01147500[2]);
    *status = *(s32 *)UNCACHED(&D_01147500[1]);
    r = *(s32 *)UNCACHED(D_01147500);
    SignalSema(D_003F9F54);
    return r;
}
