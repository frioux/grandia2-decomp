#include "common.h"

void func_00255328(void) {
}

typedef struct {
    s32 size;
} Dummy;

typedef struct {
    u8 pad0[4];
    s32 handle;
    u8 pad8[4];
    s32 size;
    s32 sectors;
    s32 unk14;
    s32 done;
    s32 total;
    u8 pad20[0x2C];
    s16 used;
    u8 pad4E[2];
    s16 state;
    u8 pad52[2];
} File;

typedef struct {
    u8 pad0[0x1A];
    char name[1];
} Dir;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    Dir *dir;
    u8 pad14[8];
    File *volatile current;
    u8 pad20[0x1060];
    File files[1];
} Work;

typedef struct {
    s32 lba;
    s32 size;
    u8 pad8[8];
} Info;

extern Work *D_002E6AE0;
extern char D_003FAC70[];
extern char *strcpy(char *, const char *);
extern s32 strcmp(const char *, const char *);
extern char *func_0029C1D0(char *, const char *);
extern s32 fsOpen(char *path);
extern s32 fsFind(char *path, Info *info);
extern s32 fsAvailable(s32 handle, void *info);
extern void func_00279E00(void);
extern void iopUpdate(void);

/* Open a file by name in the given directory and describe it. */
File *func_00255330(const char *name, Dir *dir) {
    char path[0x90];
    Info info;
    s32 i;

    for (i = 0; i < D_002E6AE0->count; i++) {
        if (D_002E6AE0->files[i].used == 0) {
            break;
        }
    }
    if (i >= D_002E6AE0->count) {
        for (;;) {
        }
    }
    if (dir != 0) {
        strcpy(path, dir->name);
    } else if (strcmp(D_002E6AE0->dir->name, D_003FAC70) != 0) {
        strcpy(path, D_002E6AE0->dir->name);
    } else {
        path[0] = 0;
    }
    func_0029C1D0(path, name);
    while ((D_002E6AE0->files[i].handle = fsOpen(path)) < 0) {
        func_00279E00();
        iopUpdate();
    }
    fsFind(path, &info);
    D_002E6AE0->current = &D_002E6AE0->files[i];
    D_002E6AE0->current->used = 1;
    D_002E6AE0->current->size = info.size;
    D_002E6AE0->current->sectors = (info.size + 0x7FF) >> 11;
    D_002E6AE0->current->unk14 = 0;
    D_002E6AE0->current->total = 0;
    D_002E6AE0->current->done = 0;
    D_002E6AE0->current->state = 0;
    while (fsAvailable(D_002E6AE0->current->handle, 0) != 0) {
        func_00279E00();
        iopUpdate();
    }
    return D_002E6AE0->current;
}
