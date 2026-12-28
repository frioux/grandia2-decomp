/* Parked: score 315. The tutorial script interpreter; a few loads of the camera blend and two jumps differ. */
#include "common.h"

typedef struct {
    s32 kind;
    s32 time;
    f32 blend;
    f32 goal[4];
    f32 zoom;
    f32 position[4];
} Camera;

typedef struct {
    s32 kind;
    s32 unk4;
    f32 x;
    f32 y;
} Mark;

typedef struct {
    s32 count;
    s32 fade;
    s32 face;
    s32 width;
    s32 line;
    u8 *script;
    s32 unk18;
    s32 pose;
    s32 unk20;
    s32 state;
    f32 x;
    f32 y;
    s32 waiting;
    s32 choice;
    u8 unk38[0x54];
    f32 alpha;
    u8 unk90[0x18];
    Camera camera;
    Mark mark;
} Tutorial;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Frame;

extern Frame D_00161808;
extern s32 D_00161818;
extern s32 D_00165B30;

extern void func_00117848(s32 a, s32 b, s32 c, s32 d);
extern void func_001173A0(s32 line, s32 length);
extern s32 TutorialCondition(s32 condition);
extern void func_001395F8(s32 arg0);
extern s32 func_00117270(s32 character, s32 line, s32 x);

extern Tutorial *gTutorial;
#define Cos (*(f32 (**)(s32))0x100598)
#define Word(script) ((script)[0] + ((script)[1] << 8))

static inline s32 ReadWord(Tutorial *t) {
    s32 value = Word(t->script);

    t->script += 2;
    return value;
}

/* Runs the tutorial's script up to the next point it has to wait. */
void TutorialStep(void) {
    Tutorial *t = gTutorial;
    u8 *script;

    for (;;) {
        switch (*t->script) {
        case 0:
            if (t->script[1] != 0) {
                t->script--;
                break;
            }
            if (t->fade == 0) {
                func_00117848(1, 0, 0xFF000000, 0x3C);
                t->fade = 0x3C;
            }
            return;
        case 2:
            t->count++;
            if (t->state < 2) {
                t->state = 2;
                t->alpha = 0.0f;
                t->line = 0;
                t->width = 0;
                func_001173A0(0, 0x200);
                func_001173A0(1, 0x200);
                func_001173A0(2, 0x200);
                t->script += 2;
                return;
            }
            t->state = 1;
            D_00161808.unk14 = 0;
            D_00161808.unk10 = 0;
            D_00161808.unk8 = 0;
            t->alpha = 1.0f;
            t->face = 0;
            break;
        case 0x17:
            t->script += 2;
            t->x = ReadWord(t);
            t->y = Word(t->script);
            break;
        case 0x1A:
            if (!(D_00161818 & 4)) {
                t->waiting = 2;
                return;
            }
            t->line = 0;
            t->width = 0;
            func_001173A0(0, 0x200);
            func_001173A0(1, 0x200);
            func_001173A0(2, 0x200);
            t->waiting = 0;
            break;
        case 0x1B:
            if (!(D_00161818 & 4)) {
                t->waiting = 1;
                return;
            }
            t->waiting = 0;
            break;
        case 0x1F:
            if (t->width > 0) {
                t->width = 0;
                t->line++;
            }
            break;
        case 0x16:
            t->script += 4;
            switch (t->script[-2] + (t->script[-1] << 8)) {
            case 0:
                t->pose = Word(t->script);
                break;
            case 1:
                if (!TutorialCondition(Word(t->script))) {
                    t->script -= 4;
                    return;
                }
                t->count++;
                break;
            case 2: {
                s32 face = Word(t->script);

                switch (face) {
                case 0:
                    t->face = 0;
                    break;
                case 1:
                    t->face = face;
                    break;
                case 2:
                    t->face = face;
                    break;
                }
                break;
            }
            case 3: {
                Camera *camera = &t->camera;
                f32 blend;

                camera->zoom = (camera->zoom - camera->blend) * (camera->time * 0.0625f) + camera->blend;
                blend = (Cos(camera->time << 11) + 1.0f) * 0.5f;
                camera->position[0] = (camera->goal[0] - camera->position[0]) * blend + camera->position[0];
                camera->position[1] = (camera->goal[1] - camera->position[1]) * blend + camera->position[1];
                camera->position[3] = (camera->goal[3] - camera->position[3]) * blend + camera->position[3];
                camera->position[2] = (camera->goal[2] - camera->position[2]) * blend + camera->position[2];
                switch (Word(t->script)) {
                case 0:
                    camera->time = 0x10;
                    camera->kind = 1;
                    camera->goal[3] = camera->position[3] * 2.0f;
                    camera->goal[2] = camera->position[2] * 2.0f;
                    camera->blend = 0.0f;
                    t->script += 8;
                    break;
                case 1:
                    camera->kind = 2;
                    t->script += 2;
                    camera->time = 0x10;
                    camera->blend = 1.0f;
                    camera->goal[0] = ReadWord(t);
                    camera->goal[1] = ReadWord(t);
                    camera->goal[2] = ReadWord(t);
                    camera->goal[3] = Word(t->script);
                    break;
                default:
                    t->script += 8;
                    break;
                }
                break;
            }
            case 4: {
                Mark *mark = &t->mark;
                s32 kind = Word(t->script);

                mark->kind = kind;
                if ((kind & 0xFF00) == 0x100) {
                    func_001395F8((kind & 0xF0) >> 4);
                    t->script += 4;
                } else {
                    t->script += 2;
                    mark->x = ReadWord(t);
                    mark->y = Word(t->script);
                }
                break;
            }
            case 5:
                D_00165B30 = Word(t->script);
                break;
            case 6:
                t->choice = ReadWord(t) - 1;
                return;
            }
            break;
        default: {
            s32 character;

            if (t->script[1] >= 0xF0) {
                character = ReadWord(t);
            } else {
                character = *t->script++;
            }
            t->width += func_00117270(character, t->line, t->width);
            return;
        }
        }
        t->script += 2;
    }
}
