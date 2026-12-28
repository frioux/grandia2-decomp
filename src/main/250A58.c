#include "common.h"

extern s32 printf(const char *, ...);
extern char D_003FA940[], D_003FA950[], D_003FA958[], D_003FA968[], D_003FA978[], D_003FA988[];
extern s32 func_0025EF30(void);
extern void njSetAspect(f32, f32);
extern void njInitVertexBuffer(s32, s32, s32, s32, s32);
extern void func_00254CD0(char *);
extern u8 D_002B3630[], D_002B35D8[][0xC], D_002AF460[];
extern void njInitTexture(u8 *, s32);
extern void *D_002B3628;
extern void *func_0025F090(s32);
extern void njInitTextureBuffer(void *, s32);
extern void njSetTextureName(u8 *, char *, s32, s32);
extern s32 njLoadTexture(u8 *);
extern void EffSpawnModelEffects(void *);
extern void IpPanelUpdate(void);
extern void njSetTexture(u8 *);

void func_00250A58(void) {
    f32 y;

    printf(D_003FA940);
    {
        s32 type = func_0025EF30();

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
    func_00254CD0(D_003FA950);
    njInitTexture(D_002B3630, 0x80);
    D_002B3628 = func_0025F090(0x200080);
    njInitTextureBuffer(D_002B3628, 0x200080);
    njSetTextureName(D_002B35D8[0], D_003FA958, 0, 0x800000);
    njSetTextureName(D_002B35D8[1], D_003FA968, 1, 0x800000);
    njSetTextureName(D_002B35D8[2], D_003FA978, 2, 0x800000);
    njSetTextureName(D_002B35D8[3], D_003FA988, 3, 0x800000);
    if (njLoadTexture(D_002AF460) == -1) {
        EffSpawnModelEffects(D_002B3628);
        IpPanelUpdate();
    } else {
        EffSpawnModelEffects(D_002B3628);
        njSetTexture(D_002AF460);
    }
}
