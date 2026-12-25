// score 575: register choice and branch shape around the 32-byte alignment
#include "common.h"

typedef struct {
    u32 base;
    u32 next;
    u32 end;
} Arena;

extern Arena D_0023A848;

//{
void func_00208AE0(s32 size) {
    u32 from = D_0023A848.next;

    D_0023A848.next = ((from & 0x1F) ? (from & ~0x1F) + 0x20 : from) + size;
}
//|
void func_00208AE0(s32 size) {
    u32 from;

    if (D_0023A848.next & 0x1F) {
        from = (D_0023A848.next & ~0x1F) + 0x20;
    } else {
        from = D_0023A848.next;
    }
    D_0023A848.next = from + size;
}
//|
void func_00208AE0(s32 size) {
    Arena *arena = &D_0023A848;
    u32 from = arena->next;
    u32 to = from;

    if (from & 0x1F) {
        to = (from & ~0x1F) + 0x20;
    }
    arena->next = to + size;
}
//}
