/* score 105: where the item argument of the size call is formed. */
#include "common.h"

typedef struct {
    s32 type;
    s32 used;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 unk18;
    s32 unk1C;
    s32 flags;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30[4];
} E;
extern E dbgWidgets[];
extern void dbgWidgetMeasure(s32 *, s32 *, E *);

E *dbgWidgetCreate(s32 a, s32 x, s32 y, s32 w, s32 h, s32 f, s32 g, s32 k) {
    s32 i;

    for (i = 0x7F; i >= 0 && dbgWidgets[i].used != 0; i--) {
    }

//{
    dbgWidgets[i].x = x;
    dbgWidgets[i].y = y;
    dbgWidgets[i].w = w;
    dbgWidgets[i].h = h;
    dbgWidgets[i].flags = 0;
    dbgWidgets[i].unk24 = 0;
    dbgWidgets[i].type = 0;
    dbgWidgets[i].unk18 = f;
    dbgWidgets[i].unk28 = 1;
    dbgWidgets[i].used = a;
    dbgWidgets[i].unk1C = g;
    dbgWidgets[i].unk2C = k;
    dbgWidgetMeasure(&dbgWidgets[i].w, &dbgWidgets[i].h, &dbgWidgets[i]);
    return &dbgWidgets[i];
//|
    {
    E *e;
    dbgWidgets[i].x = x;
    dbgWidgets[i].y = y;
    dbgWidgets[i].w = w;
    dbgWidgets[i].h = h;
    dbgWidgets[i].flags = 0;
    dbgWidgets[i].unk24 = 0;
    dbgWidgets[i].type = 0;
    dbgWidgets[i].unk18 = f;
    dbgWidgets[i].unk28 = 1;
    dbgWidgets[i].used = a;
    dbgWidgets[i].unk1C = g;
    dbgWidgets[i].unk2C = k;
    e = &dbgWidgets[i];
    dbgWidgetMeasure(&e->w, &e->h, e);
    return e;
    }
//|
    {
    E *e = &dbgWidgets[i];
    e->x = x;
    e->y = y;
    e->w = w;
    e->h = h;
    e->flags = 0;
    e->unk24 = 0;
    e->type = 0;
    e->unk18 = f;
    e->unk28 = 1;
    e->used = a;
    e->unk1C = g;
    e->unk2C = k;
    dbgWidgetMeasure(&e->w, &e->h, e);
    return e;
    }
//|
    {
    E *e = dbgWidgets + i;
    dbgWidgets[i].x = x;
    dbgWidgets[i].y = y;
    dbgWidgets[i].w = w;
    dbgWidgets[i].h = h;
    dbgWidgets[i].flags = 0;
    dbgWidgets[i].unk24 = 0;
    dbgWidgets[i].type = 0;
    dbgWidgets[i].unk18 = f;
    dbgWidgets[i].unk28 = 1;
    dbgWidgets[i].used = a;
    dbgWidgets[i].unk1C = g;
    dbgWidgets[i].unk2C = k;
    dbgWidgetMeasure(&dbgWidgets[i].w, &dbgWidgets[i].h, e);
    return e;
    }
//}
}
