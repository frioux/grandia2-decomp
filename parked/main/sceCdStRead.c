/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 790 */
#include "common.h"

#pragma nosched
typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} sceCdRMode;

extern s32 D_003F9F40;
extern s32 D_003F9F88;
extern sceCdRMode D_003F9F98;
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);
void printf(const char *, ...);
void sceSifWriteBackDCache(void *, s32);
extern char D_00400518[];
extern char D_00400548[];
extern char D_00400590[];

s32 sceCdStRead(u32 sectors, void *buf, u32 mode, s32 *error) {
    s32 got;
    s32 ret;
    s32 n;
    s32 done;
    s32 err;

    if (D_003F9F40 > 0) {
        printf(D_00400518, sectors);
    }
    got = 0;
    if (D_003F9F88 == 0) {
        return 0;
    }
    done = 0;
    sceSifWriteBackDCache(buf, sectors * 0x800);
    if (mode != 0) {
        while (1) {
            ret = sceCdStream(0, sectors - done, (u8 *)buf + done * 0x800, 2, &D_003F9F98);
            n = ret & 0xFFFF;
            err = (u32)ret >> 16;
            done += n;
            if (err != 0) {
                got = err;
                if (D_003F9F40 > 0) {
                    printf(D_00400548, done, n, sectors, err);
                }
            }
            if (done == sectors) {
                break;
            }
            if (err != 0 && n == 0) {
                break;
            }
        }
        if (D_003F9F40 > 0) {
            printf(D_00400590);
        }
        *error = got;
    } else {
        ret = sceCdStream(0, sectors, buf, 2, &D_003F9F98);
        done = ret & 0xFFFF;
        *error = (u32)ret >> 16;
    }
    return done;
}
