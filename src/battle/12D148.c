#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x10];
} Unk16E9D8Slot;

typedef struct {
    s32 state;
    s32 flags;
    f32 time;
    Unk16E9D8Slot *data;
} Unk16E9D8;

typedef struct {
    u8 pad0[0x32];
    s16 hp;
    u8 pad34[8];
} Unk12D148Stat;

typedef struct {
    s32 id;
    u8 pad4[0x70];
    s32 unk74;
    u8 pad78[0xA8];
    u8 *unk120;
} Unk12D148;

extern Unk16E9D8 D_0016E9D8[];
extern Unk16E9D8Slot *func_0010F410(s32);
extern void func_0010F570(void *);

void func_0012D148(Unk12D148 *p) {
    Unk16E9D8 *s = &D_0016E9D8[p->id];
    s32 i;
    Unk16E9D8Slot *slot;

    if (s->state != 0) {
        if (s->state == ((p->id >= 4 && *(s16 *)(p->unk120 + p->unk74 * 0x3C + 0xEE) > 0) ? 3 : 1)) {
            return;
        }
    }
    s->flags = 0;
    if (s->data != NULL) {
        func_0010F570(s->data);
        s->data = NULL;
    }
    if (p->id >= 4 && *(s16 *)(p->unk120 + p->unk74 * 0x3C + 0xEE) > 0) {
        s->state = 3;
        slot = s->data = func_0010F410(0x280);
        for (i = 0; i < 0x20; i++) {
            slot->unk0 = 0;
            slot++;
        }
        s->time = 0.0f;
    } else {
        s->state = 1;
    }
}
