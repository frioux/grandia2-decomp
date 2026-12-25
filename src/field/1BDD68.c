#include "common.h"

extern void func_001BD460();
extern void func_001BD798();
extern s32 D_00237970;

void func_001BDD68(void) {
    func_001BD460();
    func_001BD798();
}

void func_001BDD88(void) {
    s32 temp_new;
    temp_new = D_00237970 & 0x1000;
    if ((!temp_new) && (D_00237970 & 4)) {
        func_001BD798();
    }
}
