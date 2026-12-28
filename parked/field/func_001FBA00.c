#include "common.h"

extern void func_001F8B00(void);
extern s32 func_00207BD8(s32, s32, void *);
extern s32 func_00207D00(char *, s32);
extern char D_00244668[];
extern s32 D_0023A348;
extern u8 *gBattleParams;
extern s8 gFieldExit;
extern s8 gFieldNextProgram;

static inline void ClearTo(s32 *word, s32 *end) {
    while (word < end) {
        *word++ = 0;
    }
}

/* loads a program to 0x108000, runs it with the battle's parameters and goes
   to the title program when its answer says so */
void func_001FBA00(s32 arg0) {
    u32 (*program)(s32, u8 *) = (u32 (*)(s32, u8 *)) 0x108000;
    s32 info[2];
    s32 file = func_00207D00(D_00244668, D_0023A348);
    u32 result;

    if (file != 0) {
        (*(void (**)(s32, s32 *)) 0x100354)(file, &info[0]);
        (*(s32 (**)(s32, s32 *)) 0x100350)(file, &info[1]);
        func_00207BD8(file, info[1], (void *) 0x108000);
        (*(void (**)(s32)) 0x100308)(file);
        ClearTo((s32 *) ((info[1] << 11) + (s32) program), (s32 *) 0x178000);
        (*(void (**)(s32)) 0x103E64)(0);
        (*(void (**)(s32)) 0x103E64)(2);
        result = program(arg0 | 0x8000, gBattleParams);
        func_001F8B00();
        switch ((result >> 16) & 0xFFF) {
        case 0:
            break;
        case 1:
        case 2:
            gFieldExit = 1;
            gFieldNextProgram = 3;
            break;
        }
    }
}
