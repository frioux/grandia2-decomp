#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x40];
} S1020BC;

S1020BC *func_002343D8(s32 arg0) {
//{
    S1020BC *e;
    s32 i;

    for (i = 0, e = *(S1020BC **)0x1020BC; i < **(s32 **)0x1020C0; i++, e++) {
//|
    S1020BC *e;
    s32 i;

    e = *(S1020BC **)0x1020BC;
    for (i = 0; i < **(s32 **)0x1020C0; i++, e++) {
//|
    S1020BC *e = *(S1020BC **)0x1020BC;
    s32 *count = *(s32 **)0x1020C0;
    s32 i;

    for (i = 0; i < *count; i++, e++) {
//|
    s32 *count = *(s32 **)0x1020C0;
    S1020BC *e = *(S1020BC **)0x1020BC;
    s32 i;

    for (i = 0; i < *count; i++, e++) {
//}
        if (e->unk0 == arg0) {
            return e;
        }
    }
    return 0;
}
