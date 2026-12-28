#include "common.h"

/* G: 8 */

typedef struct {
    s32 next;
    s32 prev;
    s32 z;
    s32 flags;
    s32 x, y, w, h;
    s32 title;
} E;

extern E D_011415D0[];
extern s32 D_01141ED0[];
extern s32 D_00401A58;

/* Open a window in a layer of the list. */
E *func_00290550(s32 x, s32 y, s32 w, s32 h, s32 z, s32 title) {
    s32 n;
    s32 head;

    for (n = 2; n < 0x41 && (D_011415D0[n].flags & 4); n++) {
    }
    if (n >= 0x41 || z >= 0x41) {
        return 0;
    }
    head = D_01141ED0[z];
    D_011415D0[n].z = z;
    D_011415D0[n].flags = 5;
    D_01141ED0[z] = n;
    z++;
    D_011415D0[n].next = D_011415D0[head].next;
    D_011415D0[head].next = n;
    D_011415D0[n].prev = head;
    D_011415D0[D_011415D0[n].next].prev = n;
    while (D_011415D0[n].prev == D_01141ED0[z] && z < 0x40) {
        D_01141ED0[z] = n;
        z++;
    }
    if (title != 0) {
        D_011415D0[n].flags |= 0x10;
        y++;
    }
    D_00401A58++;
    D_011415D0[n].x = x;
    D_011415D0[n].y = y;
    D_011415D0[n].w = w;
    D_011415D0[n].h = h;
    D_011415D0[n].title = title;
    return &D_011415D0[n];
}
