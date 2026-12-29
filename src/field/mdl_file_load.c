/* Loading a map file's models into their tables; built without the scheduler. */
#pragma nosched
#include "common.h"

#define TAG(a, b, c, d) ((a) | (b) << 8 | (c) << 16 | (d) << 24)

typedef struct Chunk {
    s32 tag;
    s32 size;
    s32 id;
} Chunk;

typedef struct Entry {
    s32 index;
    u8 *model;
    u8 *extra;
    s32 padC;
} Entry;

typedef struct Table {
    u8 pad0[0x10];
    Entry *entries;
} Table;

typedef struct Holder {
    u8 pad0[0x24];
    struct {
        u8 pad0[0x3C];
        Table *table;
    } *model;
} Holder;

Holder *PartyGetMemberById(s32);
Table *MdlPoolGetModel(s32);

#define NEXT(c) ((Chunk *)((u8 *)(c) + (c)->size + 8))

/* Takes the models of one map's chunk into the tables they belong to. */
void MdlFileLoadTables(s32 id, u8 *data, s32 size, s32 shared) {
    Chunk *c = (Chunk *)data;
    u8 *end = (u8 *)c + size;
    Table *table;
    Entry *e;
    u8 *index;
    s32 n;

    while (c->tag != TAG('G', 'P', 'H', 'D') || c->id != id) {
        c = NEXT(c);
        if (!((u8 *)c < end)) {
            return;
        }
    }
    c = NEXT(c);
    if (!((u8 *)c < end)) {
        return;
    }
    while (c->tag != TAG('G', 'P', 'H', 'D')) {

        if (c->tag == TAG('M', 'I', 'X', 'L')) {
            s32 which = *(u8 *)&c->id;

            index = (u8 *)c + 0xA;
            n = 0;
            table = 0;
            if (shared && (which & 0x80)) {
                Holder *h = PartyGetMemberById(which & 0x7F);

                if (h != 0) {
                    table = h->model->table;
                }
            } else {
                table = MdlPoolGetModel(which);
            }
        } else {
            if (c->tag == TAG('N', 'M', 'D', 'M')) {
                e = 0;
                if (table != 0) {
                    u8 *entries = (u8 *)table->entries;
                    s32 offset = n * sizeof(Entry);
                    u8 *from = index + n;
                    s32 which;

                    e = (Entry *)(entries + offset);
                    which = *from;
                    e->extra = 0;
                    n++;
                    e->index = which;
                    e->model = (u8 *)c + 8;
                }
                c = NEXT(c);
            }
            if (c->tag == TAG('P', 'O', 'F', '0')) {
                c = NEXT(c);
            }
            if (c->tag == TAG('N', 'S', 'S', 'M')) {
                if (e != 0) {
                    e->extra = (u8 *)c + 8;
                }
                c = NEXT(c);
            }
            if (e != 0) {
                e[1].index = 0;
                e[1].model = 0;
                e[1].extra = 0;
            }
            if (c->tag != TAG('P', 'O', 'F', '0') && c->tag != TAG('G', 'A', 'M', 'T')) {
                goto next; /* matching quirk: the step is the MIXL branch's */
            }
        }
        c = NEXT(c);
        next:
        if (!((u8 *)c < end)) {
            break;
        }
    }
}
