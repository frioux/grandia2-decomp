#include "common.h"

extern s32 D_0016CBD0;
extern s32 D_0016CBF0;
extern void func_00115A70(void);
extern void func_00115F20(void);
extern void func_001160E8(void);
extern void func_001162A8(void);

void func_001159E0(void) {
    switch (D_0016CBD0) {
    case 0:
        break;
    case 1:
        func_00115A70();
        break;
    }
    switch (D_0016CBF0) {
    case 1:
        func_00115F20();
        break;
    case 2:
        func_001160E8();
        break;
    case 3:
        func_001162A8();
        break;
    }
}
