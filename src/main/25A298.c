#include "common.h"

extern char D_003FC848[];
extern void func_002A6A80(char *);
extern char D_003FC860[];
extern char D_003FC878[];
extern char D_003FC890[];
extern char D_003FC8A8[];
extern char D_003FC8C0[];
extern s32 func_0025F090();

void njLoadTexturePvmFile(void) {
    func_002A6A80(D_003FC848);
}

void njLoadTexturePvmMemory(void) {
    func_002A6A80(D_003FC860);
}

void njLoadTextureReq(void) {
    func_002A6A80(D_003FC878);
}

void njLoadTextureReqStop(void) {
    func_002A6A80(D_003FC890);
}

void njLoadTextureYUV420Num(void) {
    func_002A6A80(D_003FC8A8);
}

void njLoadTextureYUV420NumG(void) {
    func_002A6A80(D_003FC8C0);
}

s32 func_0025A2F8(void) {
    return func_0025F090();
}
