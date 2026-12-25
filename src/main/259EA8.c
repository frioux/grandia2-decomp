#include "common.h"

extern char D_003FC670[];
extern void func_002A6A80(char *);
extern char D_003FC680[];
extern char D_003FC698[];
extern char D_003FC6B0[];
extern char D_003FC6C8[];
extern char D_003FC6E0[];
extern char D_003FC6F0[];
extern char D_003FC700[];
extern char D_003FC710[];
extern char D_003FC720[];
extern char D_003FC730[];
extern char D_003FC740[];
extern char D_003FC750[];
extern char D_003FC768[];
extern char D_003FC780[];
extern char D_003FC798[];

void njInvertSqrt(void) {
    func_002A6A80(D_003FC670);
}

void njIsParalellL2L(void) {
    func_002A6A80(D_003FC680);
}

void njIsParalellL2PL(void) {
    func_002A6A80(D_003FC698);
}

void njIsParalellPL2PL(void) {
    func_002A6A80(D_003FC6B0);
}

void njKochanekSpline(void) {
    func_002A6A80(D_003FC6C8);
}

void njLightAction(void) {
    func_002A6A80(D_003FC6E0);
}

void njLightAllOff(void) {
    func_002A6A80(D_003FC6F0);
}

void njLightAllOn(void) {
    func_002A6A80(D_003FC700);
}

void njLightMotion(void) {
    func_002A6A80(D_003FC710);
}

void njLightOff(void) {
    func_002A6A80(D_003FC720);
}

void njLightOn(void) {
    func_002A6A80(D_003FC730);
}

void njLinear(void) {
    func_002A6A80(D_003FC740);
}

void njLoadCacheTexture(void) {
    func_002A6A80(D_003FC750);
}

void njLoadCacheTextureNum(void) {
    func_002A6A80(D_003FC768);
}

void njLoadCacheTextureNumG(void) {
    func_002A6A80(D_003FC780);
}

void njLoadPaletteFile(void) {
    func_002A6A80(D_003FC798);
}

typedef struct {
    u32 a, b;
} Header;

u8 *func_00259FA8(Header *header, u32 *gbix, u8 *p) {
    u32 id;
    u32 len;

    *gbix = -1;
    do {
        id = *(u32 *)p;
        p += 4;
        if (id == 0x54525650) {
            p += 4;
            *header = *(Header *)p;
            p += 8;
        } else if (id == 0x58494247) {
            len = *(u32 *)p;
            p += 4;
            *gbix = *(u32 *)p;
            p += (len >> 2) << 2;
        } else {
            return 0;
        }
    } while (id != 0x54525650);
    return p;
}
