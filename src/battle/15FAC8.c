#include "common.h"
#include "slots.h"

typedef struct {
    u8 ident[16];
    u16 type;
    u16 machine;
    u32 version;
    u32 entry;
    u32 phoff;
    u32 shoff;
    u32 flags;
    u16 ehsize;
    u16 phentsize;
    u16 phnum;
    u16 shentsize;
    u16 shnum;
    u16 shstrndx;
} ElfHeader;

typedef struct {
    u32 type;
    u32 offset;
    u32 vaddr;
    u32 paddr;
    u32 filesz;
    u32 memsz;
    u32 flags;
    u32 align;
} ElfProgram;

typedef struct {
    u32 name;
    u32 type;
    u32 flags;
    u32 addr;
    u32 offset;
    u32 size;
    u32 link;
    u32 info;
    u32 addralign;
    u32 entsize;
} ElfSection;

typedef struct {
    u32 offset;
    u32 info;
} Rel;

extern u8 D_0016C248[];
extern s32 UtilReadU32LE(u8 *p, s32 offset);
extern s32 UtilSignExtend(s32 value, s32 bits);
extern s32 ModuleRelocate(u8 *text, Rel rel, s32 low);

/* Relocates a module in place and returns its entry point. */
void *ModuleLink(u8 *file) {
    ElfHeader *elf = (ElfHeader *)file;
    ElfSection *section;
    u8 *text;
    u8 *names;
    s32 i;
    u32 j;
    s32 k;
    u32 offset;

    for (i = 0; i < elf->phnum; i++) {
        ElfProgram *program;

        offset = elf->phentsize * i + elf->phoff;
        program = (ElfProgram *)(file + offset);

        if (program->type == 1 && program->filesz != 0) {
            text = (u8 *)(program->offset + (u32)file);
        }
    }
    offset = elf->shentsize * elf->shstrndx + elf->shoff;
    section = (ElfSection *)(file + offset);
    names = file + section->offset;
    for (k = 0; k < elf->shnum; k++) {
        offset = elf->shentsize * k + elf->shoff;
        section = (ElfSection *)(file + offset);
        if ((*(s32(**)(void *, void *, s32))strncmpSlot)(D_0016C248, names + section->name, 5) == 0) {
            u8 *rels = file + section->offset;

            for (j = 0; j < section->size / section->entsize; j++) {
                s32 low = 0;

                if (rels[j * 8 + 4] == 5) {
                    u32 n;

                    for (n = j + 1; n < section->size / section->entsize; n++) {
                        if (rels[n * 8 + 4] == 6) {
                            low = UtilSignExtend(UtilReadU32LE(text, ((Rel *)rels)[n].offset) & 0xFFFF, 0x10);
                            break;
                        }
                    }
                }
                ModuleRelocate(text, ((Rel *)rels)[j], low);
            }
        }
    }
    return text + elf->entry;
}
