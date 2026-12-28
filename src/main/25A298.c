#include "common.h"

extern char D_003FC848[];
extern void scePrintf(char *);
extern char D_003FC860[];
extern char D_003FC878[];
extern char D_003FC890[];
extern char D_003FC8A8[];
extern char D_003FC8C0[];
extern s32 func_0025F090();

void njLoadTexturePvmFile(void) {
    scePrintf(D_003FC848);
}

void njLoadTexturePvmMemory(void) {
    scePrintf(D_003FC860);
}

void njLoadTextureReq(void) {
    scePrintf(D_003FC878);
}

void njLoadTextureReqStop(void) {
    scePrintf(D_003FC890);
}

void njLoadTextureYUV420Num(void) {
    scePrintf(D_003FC8A8);
}

void njLoadTextureYUV420NumG(void) {
    scePrintf(D_003FC8C0);
}

s32 func_0025A2F8(void) {
    return func_0025F090();
}
