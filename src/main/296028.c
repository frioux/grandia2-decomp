/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 D_003F9F40;
extern volatile s32 D_003F9F50;
extern volatile s32 D_003F9F54;
extern volatile s32 D_003F9F58;
extern volatile s32 D_003F9F60;
extern s32 D_003F9F64;
extern s32 D_003F9F68;
extern s32 D_003F9F6C;
extern s32 D_003F9F70;
extern s32 D_003F9F74;
extern s32 D_003F9F78;
extern s32 D_003F9F7C;
extern s32 D_003F9F80;
extern s32 D_003F9F84;
extern s32 D_011464C0;
extern s32 D_01147500[];
extern sceSifClientData D_01147948;
extern s32 D_01147A10;
void _sceCdSemaInit(void);
void func_00294A48(void);
s32 func_00294BD8(void);
s32 func_00295E48(s32);
void printf(const char *, ...);
void sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
s32 GetThreadId(void);
extern char D_00400408[];
extern char D_00400428[];

s32 sceCdInit(s32 arg0) {
    s32 ret;
    s32 i;
    s32 r1;
    s32 r2;
    s32 r3;
    s32 result;

    if (func_00295E48(1) != 0) {
        return 0;
    }
    sceSifInitRpc(0);
    D_011464C0 = GetThreadId();
    D_003F9F60 = 1;
    D_003F9F68 = -1;
    D_003F9F6C = -1;
    D_003F9F70 = -1;
    D_003F9F74 = -1;
    D_003F9F78 = -1;
    D_003F9F7C = -1;
    D_003F9F80 = -1;
    D_003F9F64 = -1;
    D_003F9F84++;
    while (1) {
        ret = sceSifBindRpc(&D_01147948, 0x80000592, 0);
        if (ret < 0) {
            if (D_003F9F40 > 0) {
                printf(D_00400408, ret, D_003F9F84);
            }
            i = 0x100000;
            do {
                i--;
            } while (i != -1);
        } else if (D_01147948.serve != 0) {
            D_01147A10 = arg0;
            D_003F9F80 = 0;
            sceSifWriteBackDCache(&D_01147A10, 4);
            ret = sceSifCallRpc(&D_01147948, 0, 0, &D_01147A10, 4, D_01147500, 0x10, 0, 0);
            break;
        } else {
            i = 0x100000;
            do {
                i--;
            } while (i != -1);
        }
    }
    if (ret < 0) {
        D_003F9F60 = 0;
        return 0;
    }
    r1 = *(s32 *)UNCACHED(&D_01147500[1]);
    r2 = *(s32 *)UNCACHED(&D_01147500[2]);
    r3 = *(s32 *)UNCACHED(&D_01147500[3]);
    result = 1;
    if (r3 != 0xFF) {
        if (r3 == 0xFE) {
            D_003F9F40 = 1;
        } else if (r1 / 256 < 2 || r2 / 256 < 2) {
            result = 2;
        }
    }
    D_003F9F60 = 0;
    switch (arg0) {
    case 0:
    case 1:
        break;
    case 5:
        if (D_003F9F40 > 0) {
            printf(D_00400428);
        }
        func_00294A48();
        D_003F9F50 = -1;
        D_003F9F54 = -1;
        D_003F9F58 = -1;
        goto out;
    }
    _sceCdSemaInit();
    func_00294BD8();
out:
    return result;
}
