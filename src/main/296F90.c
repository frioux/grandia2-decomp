/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_cd.h"

extern s32 _sceCdStreamMode;
extern sceCdRMode _sceCdStRMode;
s32 sceCdStream(u32, u32, void *, s32, sceCdRMode *);

s32 sceCdStStop(void) {
    _sceCdStreamMode = 0;
    return sceCdStream(0, 0, NULL, 3, &_sceCdStRMode);
}

extern s32 _sceCdDebug;
void printf();
void sceSifWriteBackDCache(void *, s32);
extern char D_00400518[];
extern char D_00400548[];
extern char D_00400590[];

s32 sceCdStRead(u32 sectors, void *buf, u32 mode, s32 *error) {
    s32 got;
    s32 n;
    s32 ret;
    s32 done;
    s32 size;

    if (_sceCdDebug > 0) {
        do {
            printf(D_00400518, sectors, mode);
        } while (0);
    }
    /* the empty loops keep the disc's register allocation */
    do {
        got = 0;
    } while (0);
    if (_sceCdStreamMode == 0) {
        return 0;
    }
    done = 0;
    size = sectors * 0x800;
    sceSifWriteBackDCache(buf, size);
    if (mode != 0) {
        do {
            ret = sceCdStream(0, sectors - done, (u8 *)buf + done * 0x800, 2, &_sceCdStRMode);
            n = ret & 0xFFFF;
            mode = (u32)ret >> 16;
            done += n;
            if (mode != 0) {
                got = mode;
                if (_sceCdDebug > 0) {
                    printf(D_00400548, done, n, sectors, mode);
                }
            }
        } while (done != sectors && (mode == 0 || n != 0));
        if (_sceCdDebug > 0) {
            printf(D_00400590);
        }
        *error = got;
    } else {
        ret = sceCdStream(0, sectors, buf, 2, &_sceCdStRMode);
        mode = (u32)ret >> 16;
        done = ret & 0xFFFF;
        *error = mode;
    }
    return done;
}
