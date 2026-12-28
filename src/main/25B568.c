#include "common.h"

extern char D_003FCC40[];
extern void scePrintf(char *);
extern char D_003FCC58[];
extern char D_003FCC70[];
extern char D_003FCC90[];
extern char D_003FCCA8[];
extern char D_003FCCC0[];
extern char D_003FCCD0[];
extern char D_003FCCF0[];
extern char D_003FCD08[];
extern char D_003FCD20[];
extern char D_003FCD40[];
extern char D_003FCD60[];

void njReLoadTextureNumG(void) {
    scePrintf(D_003FCC40);
}

void njReLoadTexturePartNum(void) {
    scePrintf(D_003FCC58);
}

void njReLoadTexturePartNumG(void) {
    scePrintf(D_003FCC70);
}

void njReLoadVQCodebookNum(void) {
    scePrintf(D_003FCC90);
}

void njReLoadVQCodebookNumG(void) {
    scePrintf(D_003FCCA8);
}

void njReadBinary(void) {
    scePrintf(D_003FCCC0);
}

void njReadRectangleTexturePartNum(void) {
    scePrintf(D_003FCCD0);
}

void func_0025B5D8(void) {
}

void njReadTextureNum(void) {
    scePrintf(D_003FCCF0);
}

void njReadTextureNumG(void) {
    scePrintf(D_003FCD08);
}

void njReleaseCacheTextureAll(void) {
    scePrintf(D_003FCD20);
}

void njReleaseCacheTextureNum(void) {
    scePrintf(D_003FCD40);
}

void njReleaseCacheTextureNumG(void) {
    scePrintf(D_003FCD60);
}

typedef struct  {
    s32 unk0[2];
    u8 *tex;
} E;
typedef struct  {
    E *list;
    u32 count;
} L;
extern s32 func_00272B68(u8 *, s32);

s32 njReleaseTexture(L *l) {
    u32 i;
    for (i = 0; i < l->count; i++) {
        func_00272B68(l->list[i].tex, 0);
    }
    return 1;
}
