#include "common.h"

extern void func_001852A0(s32);
extern s32 titleTextWork;
extern s32 D_0018BA98;
extern s32 D_0018BA9C;
extern s32 D_0018BAA0;

void func_0017E408(s32 arg0) {
    if (arg0 != 0) {
        func_001852A0(D_0018BA98);
        func_001852A0(D_0018BA9C);
        func_001852A0(D_0018BAA0);
    }
    func_001852A0(titleTextWork);
}
