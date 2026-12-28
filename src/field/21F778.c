#include "common.h"
#include "slots.h"

typedef struct  {
    u32 magic;
    s32 unk4;
    s32 size;
} S21F778File;
typedef struct  {
    u8 pad0[2];
    s16 id;
    u8 pad4;
    u8 flags;
    u8 pad6[0x16];
    s32 models[4];
    S21F778File *files[4];
} S21F778;
typedef struct  {
    u8 pad0[0x40];
    u16 refs;
} S21F778Model;
typedef struct  {
    u8 pad0[8];
    s32 buffer;
} S21F778Tex;
extern s32 *D_0024950C;
extern S21F778 *func_0021F700(s32);
extern void func_00233A88(s32);
extern s32 func_00233D00(void *);
extern S21F778Model *func_00234328(s32);

void func_0021F778(s32 id) {
    S21F778 *bg;
    S21F778File *file;
    S21F778Tex *tex;
    s32 count;
    s32 i;
    s32 j;
    void (**draw)(S21F778Tex *, void *);
    count = *D_0024950C;
    for (i = 0; i < count; i++) {
        bg = func_0021F700(i);
        if ((!(bg->flags & 1)) && (bg->id == id)) {
            for (j = 0; j < 4; j++) {
                if (bg->models[j] != 0) {
                    file = bg->files[j];
                    if (file->magic == 0x4332364C) {
                        tex = (*((S21F778Tex *(**)(s32)) memAllocSlot))(file->size);
                        draw = (void (**)(S21F778Tex *, void *)) func_00251D88Slot;
                        (*draw)(tex, file + 1);
                        func_00233A88(tex->buffer);
                        func_00233D00(tex);
                        (*((void (**)(S21F778Tex *)) memFreeSlot))(tex);
                    } else {
                        func_00233D00(file);
                    }
                    func_00234328(bg->models[j])->refs++;
                }
            }
            bg->flags |= 1;
            break;
        }
    }
}

typedef struct  {
    u8 unk0[2];
    s16 id;
    u8 unk4;
    u8 flags;
    u8 pad6[0x16];
    s32 handles[4];
} S21F8C8;

void func_0021F8C8(s32 id) {
    s32 n = *D_0024950C;
    s32 i = 0;
    s32 *new_var3;
    s32 *new_var;
    s32 mask = -2;
    S21F8C8 *e;
    s32 *p;
    s32 j;
    s32 new_var2;
    while (i < n) {
        new_var2 = i++;
        e = (S21F8C8 *) func_0021F700(new_var2);
        if ((e->flags & 1) && (e->id == id)) {
            new_var3 = e->handles;
            if (1) {
            }
            p = new_var3;
            for (j = 3; j >= 0; j--) {
                new_var2 = *p;
                if (new_var2 != 0) {
                    njReleaseTextureNumG();
                }
                p++;
            }
            new_var = &mask;
            e->flags &= *new_var;
            break;
        }
    }
}
