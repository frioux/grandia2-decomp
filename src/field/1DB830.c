#include "common.h"

typedef struct Ptr100 {
    s32 count;
    s32 items[0x100];
} Ptr100;

extern Ptr100 *D_00238DEC;
void NoteLogAdd(s32, s32);

void func_001DB830(s32 x) {
    if (D_00238DEC->count >= 0x100) {
        NoteLogAdd(0x80001, 0);
    } else {
        D_00238DEC->items[D_00238DEC->count++] = x;
    }
}
