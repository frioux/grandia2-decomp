#include "common.h"

extern s32 printf(const char *, ...);
extern char D_003FA940[], D_003FA950[], D_003FA958[], D_003FA968[], D_003FA978[], D_003FA988[];
extern s32 syCblCheckBroadcast(void);
extern void njSetAspect(f32, f32);
extern void njInitVertexBuffer(s32, s32, s32, s32, s32);
extern void gdFsChangeDir(char *);
extern u8 sysAlertTexMemList[], sysAlertTexNames[][0xC], sysAlertTexlist[];
extern void njInitTexture(u8 *, s32);
extern void *sysAlertTextureBuffer;
extern void *memAlloc(s32);
extern void njInitTextureBuffer(void *, s32);
extern void njSetTextureName(u8 *, char *, s32, s32);
extern s32 njLoadTexture(u8 *);
extern void memFree(void *);
extern void njExitTexture(void);
extern void njSetTexture(u8 *);

void initAlert(void) {
    f32 y;

    printf(D_003FA940);
    {
        s32 type = syCblCheckBroadcast();

        if (type == 1) {
            goto one;
        }
        if (type == 0) {
            goto zero;
        }
        if (type == 2) {
            goto two;
        }
        goto done;
    one:
        y = 1.0f;
        goto done;
    zero:
        y = 0.91f;
        goto done;
    two:
        y = 1.09f;
    done:;
    }
    njSetAspect(1.0f, y);
    njInitVertexBuffer(0x27100, 0, 0x27100, 0, 0);
    gdFsChangeDir(D_003FA950);
    njInitTexture(sysAlertTexMemList, 0x80);
    sysAlertTextureBuffer = memAlloc(0x200080);
    njInitTextureBuffer(sysAlertTextureBuffer, 0x200080);
    njSetTextureName(sysAlertTexNames[0], D_003FA958, 0, 0x800000);
    njSetTextureName(sysAlertTexNames[1], D_003FA968, 1, 0x800000);
    njSetTextureName(sysAlertTexNames[2], D_003FA978, 2, 0x800000);
    njSetTextureName(sysAlertTexNames[3], D_003FA988, 3, 0x800000);
    if (njLoadTexture(sysAlertTexlist) == -1) {
        memFree(sysAlertTextureBuffer);
        njExitTexture();
    } else {
        memFree(sysAlertTextureBuffer);
        njSetTexture(sysAlertTexlist);
    }
}
