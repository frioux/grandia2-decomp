#include "common.h"

extern s32 func_00251EA8(const char *, s32);
extern void func_00254F60(s32, void *);
extern void *func_0025F090(s32);
extern void func_00251F00(s32, s32, void *);
extern void func_00254D90(s32);
extern s32 func_00279E30(void *);
extern void func_0025EF90(void *);
extern void func_0025EF78(void *);
extern s32 func_0025EF48(void);
extern void func_0027A990(s32, void *);
extern char D_003FA8B0[];
extern char D_003FA8B8[];
extern void *D_002AF4F0;

typedef struct  {
    void *mem0;
    void *mem1;
    s32 size;
    s32 pad;
    u8 info[0x4000];
    s32 flag;
    u8 pad2[0xC];
    s32 sectors;
    s32 mode;
} S;

s32 func_00250320(void) {
    S s;
    s32 f;
    void *m;
    f = func_00251EA8(D_003FA8B0, 0);
    if (f == 0) {
        return -1;
    }
    func_00254F60(f, &s.sectors);
    D_002AF4F0 = func_0025F090(s.sectors << 11);
    func_00251F00(f, s.sectors, D_002AF4F0);
    func_00254D90(f);
    f = func_00251EA8(D_003FA8B8, 0);
    if (f == 0) {
        return -1;
    }
    func_00254F60(f, &s.sectors);
    m = func_0025F090(s.sectors << 11);
    func_00251F00(f, s.sectors, m);
    func_00254D90(f);
    s.mem0 = D_002AF4F0;
    s.mem1 = m;
    s.size = s.sectors << 11;
    if (func_00279E30(&s) < 0) {
        return -1;
    }
    func_0025EF90(s.info);
    func_0025EF78(&s.mode);
    func_0025EF48();
    if (s.mode == 0) {
        s.flag = 0;
    } else {
        s.flag = 1;
    }
    func_0027A990(0x100, &s.flag);
    return 0;
}
