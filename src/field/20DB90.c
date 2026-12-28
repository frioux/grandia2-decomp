#include "common.h"

extern s32 func_002093F8(s32 *);
extern s32 func_00209718();
typedef struct {
    s32 count;
    void *items[1];
} ItemList;

extern ItemList *evtAreaTable;
extern void func_0020DF80(void *);
extern s32 D_00239ED8;
extern s32 D_00248B58;
extern s32 func_00209678();
extern s32 func_0020DD10();

void func_0020DB90(void) {
    func_002093F8(&D_00239ED8);
    func_00209718();
    D_00248B58 = 0;
    evtAreaTable->count = 0;
}

void func_0020DBD0(void) {
    func_002093F8(&D_00239ED8);
    func_0020DD10();
    func_00209678();
    D_00248B58 = 0;
    evtAreaTable->count = 0;
}

void func_0020DC18(void *item) {
    s32 count = evtAreaTable->count;

    evtAreaTable->items[count] = item;
    evtAreaTable->count = count + 1;
    func_0020DF80(item);
}
