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
extern void func_0012D358(Unk12EB70 *);
extern void func_0012DA98(Unk12EB70 *);
extern void func_0012E010(Unk12EB70 *);
extern void func_0012E358(Unk12EB70 *);
extern void func_0012E6E8(Unk12EB70 *);

void func_0012EBF8(Unk12EB70 *p) {
    if (D_00165640 != 0x80) {
        return;
    }
    if (D_0016E9D8[p->id].state > 0) {
        switch (D_0016E9D8[p->id].state) {
        case 1:
            func_0012D358(p);
            break;
        case 3:
            func_0012DA98(p);
            break;
        }
    }
    func_0012E010(p);
    func_0012E358(p);
    func_0012E6E8(p);
}
