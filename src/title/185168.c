#include "common.h"

extern s32 func_00179BA8(void);
extern void func_00178E28(void);
extern void func_00179ED8(void);

void func_00185168(void) {
    (*(void (**)(void))0x100384)();
}

s32 func_00185190(char *name) {
    s32 i;
    s32 result;

    for (i = 0; i < 0x1F; i++) {
        if (func_00179BA8() == 1) {
            func_00178E28();
        }
        result = (*(s32 (**)(char *))0x100300)(name);
        switch (result) {
        case 0:
            return 0;
        case -0x17:
        case -0x1D:
            func_00178E28();
            break;
        }
        if (func_00179BA8() == 1) {
            func_00178E28();
        }
        func_00179ED8();
    }
    func_00178E28();
    NO_TAIL_CALL();
}
