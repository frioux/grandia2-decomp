/* score 43 - near miss, registers or instruction order differ */
#include "common.h"

extern s32 D_00248724;
extern s32 D_00248728;
extern s32 func_00207A38(s32, s32);
extern void func_00207AB0(s32, s32, s32);
extern s32 func_00207AF8(s32);
extern s32 func_00234088(s32, s32);

void func_0020BBF0(s32 keep) {
    s32 unused[4];
    s32 file;
    s32 sectors;
    int new_var;
    s32 size;
    s32 buffer;
    void (*close)(s32);
    file = func_00207A38(0x82, 1);
    new_var = 0;
    sectors = (*((s32 (**)(s32)) 0x100018))(file);
    if (keep != new_var) {
  do { } while (new_var);
        size = sectors << 11;
        do {
            buffer = D_00248724;
            D_00248728 = size;
        }
        while (new_var);
    } else {
        size = sectors << 11;
        buffer = (*((s32 (**)(s32)) 0x1017A8))(size);
    }
    func_00207AB0(file, sectors, buffer);
    while (func_00207AF8(file) != 3) {
    }
    (*((void (**)(s32)) 0x100004))(file);
    if (keep == new_var) {
        func_00234088(buffer, size);
        (*((s32 (**)(s32)) 0x101798))(buffer);
    }
}
