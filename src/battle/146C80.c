#include "common.h"
#include "battle.h"

typedef struct {
    s32 character;
    u8 unk4[0xDC];
} Party;

typedef struct {
    s32 kind;
    u8 unk4[0x204];
} Enemy;

extern s32 D_0017042C;
extern s32 D_00170430;
extern void *D_00161878;
extern Party D_00163708[];
extern Enemy D_00163268[];
extern s32 func_00146230(Party *member);
extern s32 func_00146AF0(Enemy *enemy);
extern void func_00145708(void);
extern void func_00108AB8(void);

s32 func_00146C80(void) {
    if (D_0017042C < 4) {
        if (D_00163708[D_0017042C].character != 0) {
            if (func_00146230(&D_00163708[D_0017042C]) != 0) {
                D_0017042C++;
            }
        } else {
            D_0017042C++;
        }
    } else if (D_0017042C < 12) {
        if (D_00163268[D_0017042C].kind != 0) {
            if (func_00146AF0(&D_00163268[D_0017042C]) != 0) {
                D_0017042C++;
            }
        } else {
            D_0017042C++;
        }
    } else if (D_0017042C == 12) {
        func_00145708();
        if (D_00170430 == 0) {
            D_0017042C++;
            (*(void (**)(void *))0x101798)(D_00161878);
            D_00161878 = 0;
            func_00108AB8();
            return 1;
        }
    } else {
        return 1;
    }
    return 0;
}
