#include "common.h"

typedef struct {
    u8 pad0[0x24];
    void *model;
} Obj1CBEF0;

typedef struct {
    u16 unk0;
    s16 count;
} List1CBEF0;

extern Obj1CBEF0 *func_001CEE38(s32 index);
extern Obj1CBEF0 *func_0020D248(s32 id);
extern void func_00216EC0(void *model);

void func_001CBEF0(List1CBEF0 *list) {
    s32 n = list->count;
    s32 i;

    for (i = 0; i < n; i++) {
        Obj1CBEF0 *o = func_001CEE38(i);
        if (o == 0) {
            break;
        }
        func_00216EC0(o->model);
    }
    func_00216EC0(func_0020D248(9)->model);
    func_00216EC0(func_0020D248(8)->model);
}
