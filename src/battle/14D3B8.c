#include "common.h"
#include "btl_panel.h"

typedef struct {
    s32 kind;
    s32 time;
    f32 blend;
    f32 goal[4];
    f32 zoom;
    f32 position[4];
} Camera;

typedef struct {
    s32 count;
    s32 fade;
    s32 face;
    s32 width;
    s32 line;
    u8 *script;
    u8 *start;
    s32 pose;
    s32 unk20;
    s32 state;
    f32 x;
    f32 y;
    s32 waiting;
    s32 choice;
    u8 unk38[0x44];
    Panel panel;
    Camera camera;
} Tutorial;

extern Tutorial *gTutorial;

void TutorialStart(void) {
    Tutorial *tutorial = gTutorial;
    Panel *panel;
    Camera *camera;

    tutorial->x = 60.0f;
    tutorial->y = 64.0f;
    tutorial->count = 1;
    tutorial->fade = 0;
    tutorial->width = 0;
    tutorial->line = 0;
    tutorial->face = 0;
    tutorial->pose = 8;
    tutorial->waiting = 0;
    tutorial->unk20 = 8;
    tutorial->script = tutorial->start;
    tutorial->panel.width = 520.0f;
    panel = &tutorial->panel;
    panel->height = 86.0f;
    panel->z = -1.15f;
    panel->alpha = 0.0f;
    panel->kind = 0;
    panel->top[0].color = panel->top[1].color = 0xE0000020;
    panel->bottom[0].color = panel->bottom[1].color = 0xA04020A0;
    camera = &tutorial->camera;
    camera->time = 0;
    camera->blend = camera->zoom = panel->alpha;
    camera->position[0] = 320.0f;
    camera->position[1] = 240.0f;
    camera->goal[0] = 320.0f;
    camera->goal[1] = 240.0f;
    camera->goal[2] = camera->position[2] = 400.0f;
    camera->goal[3] = camera->position[3] = 400.0f;
}
