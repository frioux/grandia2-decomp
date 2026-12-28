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

s32 func_00296710(void) {
    if (func_00295EB8(3) == 0) {
        return -1;
    }
    if (sceSifCallRpc(&D_01147920, 4, 0, NULL, 0, D_01147500, 4, NULL, NULL) < 0) {
        SignalSema(D_003F9F54);
        return -1;
    }
    SignalSema(D_003F9F54);
    return *(s32 *)UNCACHED(D_01147500);
}
