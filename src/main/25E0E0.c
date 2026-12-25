#include "common.h"

extern char D_003FD228[];
extern void func_002A6A80(char *);
extern char D_003FD248[];
extern char D_003FD268[];
extern char D_003FD288[];
extern char D_003FD2A8[];
extern char D_003FD2D0[];
extern char D_003FD2F0[];
extern char D_003FD310[];
extern char D_003FD340[];

void njCnkSetGaMultiSpotLight(void) {
    func_002A6A80(D_003FD228);
}

void njCnkSetGaMultiSpotLightAlpha(void) {
    func_002A6A80(D_003FD248);
}

void njCnkSetGaMultiSpotLightAngle(void) {
    func_002A6A80(D_003FD268);
}

void njCnkSetGaMultiSpotLightColor(void) {
    func_002A6A80(D_003FD288);
}

void njCnkSetGaMultiSpotLightMatrices(void) {
    func_002A6A80(D_003FD2A8);
}

void njCnkSetGaMultiSpotLightPoint(void) {
    func_002A6A80(D_003FD2D0);
}

void njCnkSetGaMultiSpotLightRange(void) {
    func_002A6A80(D_003FD2F0);
}

void njCnkSetGaMultiSpotLightSpecularIntensity(void) {
    func_002A6A80(D_003FD310);
}

void njCnkSetGaMultiSpotLightVector(void) {
    func_002A6A80(D_003FD340);
}

void func_0025E170(void) {
}

void func_0025E178(void) {
}

void func_0025E180(void) {
}

void func_0025E188(void) {
}

void func_0025E190(void) {
}

void func_0025E198(void) {
}

void func_0025E1A0(void) {
}

void func_0025E1A8(void) {
}

void func_0025E1B0(void) {
}

void func_0025E1B8(void) {
}

void func_0025E1C0(void) {
}

void func_0025E1C8(void) {
}

void func_0025E1D0(void) {
}

void func_0025E1D8(void) {
}

void func_0025E1E0(void) {
}

void func_0025E1E8(void) {
}

void func_0025E1F0(void) {
}

void func_0025E1F8(void) {
}

void func_0025E200(void) {
}

void func_0025E208(void) {
}

void func_0025E210(void) {
}

void func_0025E218(void) {
}

void func_0025E220(void) {
}

void func_0025E228(void) {
}

void func_0025E230(void) {
}

void func_0025E238(void) {
}

void func_0025E240(void) {
}

void func_0025E248(void) {
}

void func_0025E250(void) {
}

void func_0025E258(void) {
}

void func_0025E260(void) {
}

void func_0025E268(void) {
}

void func_0025E270(void) {
}

void func_0025E278(void) {
}

void func_0025E280(void) {
}

void func_0025E288(void) {
}

void func_0025E290(void) {
}

void func_0025E298(void) {
}

void func_0025E2A0(void) {
}

void func_0025E2A8(void) {
}

void func_0025E2B0(void) {
}

void func_0025E2B8(void) {
}

void func_0025E2C0(void) {
}

void func_0025E2C8(void) {
}

void func_0025E2D0(void) {
}

void func_0025E2D8(void) {
}

void func_0025E2E0(void) {
}

void func_0025E2E8(void) {
}

void func_0025E2F0(void) {
}

void func_0025E2F8(void) {
}

void func_0025E300(void) {
}

void func_0025E308(void) {
}

void func_0025E310(void) {
}

void func_0025E318(void) {
}

void func_0025E320(void) {
}

void func_0025E328(void) {
}

void func_0025E330(void) {
}

void func_0025E338(void) {
}

void func_0025E340(void) {
}

typedef struct {
    s32 unk0;
    u16 buttons;
    s8 rx, ry, lx, ly;
    u8 press[12];
} P;
extern s32 func_0027D418(s32, s32, u8 *);

static inline s32 dead(s8 v) {
    return v < 0 ? -v : v;
}

u32 func_0025E348(P *p, s32 port) {
    u8 buf[0x20];
    s32 i;

    if (func_0027D418(port, 0, buf) == 0) {
        return 0;
    }
    if (buf[0] == 0) {
        p->buttons = ~((buf[2] << 8) | buf[3]);
        p->rx = buf[4] + 0x80;
        p->ry = buf[5] + 0x80;
        p->lx = buf[6] + 0x80;
        p->ly = buf[7] + 0x80;
        if (dead(p->lx) <= 0x20) {
            p->lx = 0;
        }
        if (dead(p->ly) <= 0x20) {
            p->ly = 0;
        }
        if (dead(p->rx) <= 0x20) {
            p->rx = 0;
        }
        if (dead(p->ry) <= 0x20) {
            p->ry = 0;
        }
        for (i = 0; i < 12; i++) {
            p->press[i] = buf[8 + i];
        }
    }
    return buf[1] >> 4;
}
