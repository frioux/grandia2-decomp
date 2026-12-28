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
s32 func_00295EB8(s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void SignalSema(s32);

s32 sceCdGetDiskType(void) {
    if (func_00295EB8(1) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&D_01147920, 3, 0, NULL, 0, D_01147500, 4, NULL, NULL) < 0) {
        SignalSema(D_003F9F54);
        return 0;
    }
    SignalSema(D_003F9F54);
    return *(s32 *)UNCACHED(D_01147500);
}
