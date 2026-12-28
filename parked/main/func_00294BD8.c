/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct  {
    u32 header[9];
    void *serve;
} sceSifClientData;
extern s32 D_003F9F40;
extern s32 D_003F9F64;
extern sceSifClientData D_011465A0;
extern s32 D_011465C8;

s32 func_00294BD8(void);
void _sceCdGenericCallback(s32 *);
void printf(const char *, ...);
void sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
extern char D_00400238[];

s32 func_00294BD8(void) {
    s32 n;
    s32 i;
    sceSifInitRpc(0);
    if (D_003F9F64 < 0) {
        n = 0;
        while (1) {
            if (sceSifBindRpc(&D_011465A0, 0x80000596, 0) < 0) {
                if (D_003F9F40 > 0) {
                    printf(D_00400238);
                }
                for (i = 0x100000; i != (-1); i--) {
                }
                continue;
            }
            if (D_011465A0.serve != 0) {
                break;
            }
            for (i = 0x100000; i != (-1); i--) {
            }
            if ((n++) > 0x10) {
                return 0;
            }
        }
        do {
            D_003F9F64 = 0;
        }
        while (0);
    }
    D_011465C8 = 0xB;
    return sceSifCallRpc(&D_011465A0, 1, 1, (void *) 0, 0, (void *) 0, 0, _sceCdGenericCallback, &D_011465C8) > (u16)(-1);
}
