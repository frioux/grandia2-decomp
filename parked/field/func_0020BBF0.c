/* score 103 - same size, a few registers or instructions in another order */
#include "common.h"

extern s32 D_00248724;
extern s32 D_00248728;
extern s32 func_00207A38(s32, s32);
extern void func_00207AB0(s32, s32, s32);
extern s32 func_00207AF8(s32);
extern void func_00234088(s32, s32);

void func_0020BBF0(s32 keep) {
    s32 file;
    s32 sectors;
    s32 size;
    s32 buffer;
    void (*close)(s32);

    file = func_00207A38(0x82, 1);
    sectors = (*(s32 (**)(s32)) 0x100018)(file);

    if (keep != 0) {
        size = sectors << 11;
        do {
            buffer = D_00248724;
            D_00248728 = size;
        } while (0);
    } else {
        size = sectors << 11;
        buffer = (*(s32 (**)(s32)) 0x1017A8)(size);
    }
    func_00207AB0(file, sectors, buffer);
    while (func_00207AF8(file) != 3) {
    }
    (*(void (**)(s32)) 0x100004)(file);
    if (keep == 0) {
        func_00234088(buffer, size);
        (*(void (**)(s32)) 0x101798)(buffer);
    }
}
