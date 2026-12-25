#include "common.h"

typedef struct {
    s32 state;
    s32 flags;
    f32 time;
    void *data;
} Unk16E9D8;

typedef struct {
    s32 id;
} Unk12EB70;

extern Unk16E9D8 D_0016E9D8[];
extern s32 D_00165640;
extern void func_0012D250(Unk12EB70 *);
extern void func_0012D820(Unk12EB70 *);
extern void func_0012DDF0(Unk12EB70 *);
extern void func_0012E2A0(Unk12EB70 *);
extern void func_0012E4C8(Unk12EB70 *);

void func_0012EB70(Unk12EB70 *p) {
    if (D_0016E9D8[p->id].state > 0) {
        switch (D_0016E9D8[p->id].state) {
        case 1:
            func_0012D250(p);
            break;
        case 3:
            func_0012D820(p);
            break;
        }
    }
    func_0012DDF0(p);
    func_0012E2A0(p);
    func_0012E4C8(p);
}
