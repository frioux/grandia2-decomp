#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Point;

typedef struct {
    u8 prop;
    u8 first;
    u8 last;
    u8 pad3;
    u8 loop;
    u8 time;
    u8 pad6[5];
    u8 step;
    Point points[12];
} Path;

typedef struct {
    s16 timer;
    u8 pad2[0x1E];
    Path path;
} Command;

extern void func_001E3F18(Command *);
extern void func_001E70E0(void *, Vector *);
extern void *func_0020DD80(s32);
extern void *func_00216C98(void *, s32);

/* script: notes where the bones `first` to `last` of a prop are */
void func_001F0FC8(Command *command) {
    Path *path = &command->path;
    Vector where;
    void *model;
    s32 first;
    s32 last;
    u8 i;

    command->timer = path->time;
    if (path->loop != 0) {
        path->step = path->time;
    } else {
        path->step = 0;
    }
    model = func_0020DD80(command->path.prop);
    last = path->last;
    first = path->first;
    if (model == 0 || last - first >= 12) {
        func_001E3F18(command);
        return;
    }
    for (i = first; path->last >= i; i++) {
        void *bone = func_00216C98(model, i);

        if (bone == 0) {
            func_001E3F18(command);
            return;
        }
        func_001E70E0(bone, &where);
        path->points[i - path->first].x = where.x;
        path->points[i - path->first].y = where.y;
        path->points[i - path->first].z = where.z;
    }
}
