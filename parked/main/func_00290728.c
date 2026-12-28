/* score 195: register numbering around the index computation. */
#include "common.h"
/* G: 8 */

typedef struct  {
    s32 next;
    s32 prev;
    s32 z;
    s32 flags;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 title;
} Window;
extern Window D_011415D0[];
extern s32 D_01141ED0[];
extern s32 D_00401A58;
extern s32 D_00401A5C;

void func_00290728(Window *window) {
    s32 index;
    s32 i;
    s32 next;
    s32 prev;
    s32 z;
    for (i = 0; i < 0x40; i++) {
        if (window == (&D_011415D0[i])) {
            break;
        }
    }
    index = (((u32) window) - ((u32) D_011415D0)) / (sizeof(Window));
    D_011415D0[index].flags = 0;
    prev = D_011415D0[index].prev;
    next = D_011415D0[index].next;
    D_011415D0[prev].next = next;
    D_011415D0[next].prev = prev;
    z = D_011415D0[index].z;
    D_01141ED0[z] = prev;
    for (z++; (index == D_01141ED0[z]) && (z < 0x40); z++) {
        D_01141ED0[z] = prev;
    }
    D_011415D0[index].z = 0;
    if (index == D_00401A5C) {
        do {
            D_00401A5C = D_011415D0[index].next;
        }
        while (0);
    }
    D_00401A58--;
}
