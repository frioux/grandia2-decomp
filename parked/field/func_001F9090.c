/* not yet matching. */
#include "common.h"

typedef struct {
    s8 kind;
    s32 unk4;
    u16 unk8;
} Entry;

extern Entry D_00239380[];
extern char D_00244578[];
extern char *func_00208AE0(s32);
extern void func_00207D28(char *);
extern void func_00207950(s32, s32, char *, u16);

void func_001F9090(void) {
    char *buffer = func_00208AE0(0xC18);
    s32 offset = 0;
    Entry *entry;

    func_00207D28(D_00244578);
    for (entry = D_00239380; entry->kind != 0; entry++) {
        func_00207950(entry->kind, entry->unk4, buffer + offset, entry->unk8);
        offset += (*(s32 (**)(s32)) 0x100024)(entry->kind);
    }
}
