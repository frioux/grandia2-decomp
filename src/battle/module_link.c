/* Loading relocatable code: reading numbers, relocating a module and linking it. */
#include "common.h"
#include "slots.h"

typedef struct {
    u32 offset;
    u32 info;
} Rel;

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

extern u8 moduleRelSectionPrefix[];

u32 UtilReadU32LE(u8 *p, s32 offset) {
    u32 value = 0;

    if (p != 0) {
        p += offset;
        value = (p[3] << 24) | (p[2] << 16) | (p[1] << 8) | p[0];
    }
    return value;
}

void UtilWriteU32LE(u8 *p, s32 offset, u32 value) {
    if (p == 0) {
        return;
    }
    p += offset;
    p[1] = value >> 8;
    p[2] = value >> 16;
    p[0] = value;
    p[3] = value >> 24;
}

s32 UtilSignExtend(s32 arg0, s32 arg1) {
    s32 var_a0;

    var_a0 = arg0;
    if ((var_a0 >> (arg1 - 1)) & 1) {
        var_a0 |= -1 << arg1;
    }
    return var_a0;
}

u32 UtilFixedRound(s32 arg0) {
    return (u32) (arg0 + 0x8000) >> 0x10;
}

/* Applies one MIPS relocation to a module's text. */
s32 ModuleRelocate(u8 *text, Rel rel, s32 low) {
    u32 word = UtilReadU32LE(text, rel.offset);
    u32 part;
    switch (rel.info & 0xFF) {
        case 1:
            part = (((word & 0xFFFF) + low) + ((u32) text)) & 0xFFFF;
            UtilWriteU32LE(text, rel.offset, part | (word & ((int) 0xFFFF0000)));
            break;
        case 2:
            UtilWriteU32LE(text, rel.offset, (word + low) + ((u32) text));
            break;
        case 4:
                part = ((((word & 0x3FFFFFF) << 2) + low) + ((u32) text));
                part &= 0xFFFFFFF;
                UtilWriteU32LE(text, rel.offset, (word & 0xFC000000) | ((part & 0xFFFFFFF) >> 2));
            break;
        case 5:
            part = (word << 15) << 1;
            UtilWriteU32LE(text, rel.offset, (word & 0xFFFF0000) | UtilFixedRound((part + low) + ((u32) text)));
            break;
        case 6:
                part = (((word & 0xFFFF) + low) + ((u32) text)) & 0xFFFF;
                UtilWriteU32LE(text, rel.offset, (word & 0xFFFF0000) | part);
            break;
    }
    return 1;
}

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
        if ((*(s32(**)(void *, void *, s32))strncmpSlot)(moduleRelSectionPrefix, names + section->name, 5) == 0) {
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
