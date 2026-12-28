/*
 * g2score: compile candidate C and score it against the disc's code, as fast
 * as the two compiler processes allow. Python generates candidates; everything
 * that happens per candidate happens here.
 *
 *   g2score -j N -I includedir -w workdir -c cc1 [-C later-cc1] -a ee-as [-A old-as] -i image -v vram
 *
 * stdin:
 *   S <name> <hexaddr>                        a symbol the linker would know
 *   T <func> <hexaddr> <n> <hexword>...       a function's original code
 *   J <id> <G> <flags> <len> <func>...\n<len bytes>   compile a source, score functions
 *       (flags: 1 without the first scheduling pass, 2 without optimisation)
 * stdout, one line per job and function, in completion order:
 *   R <id> <func> <score> \t <notes> \t <hexword>...   (our linked code)
 *
 * The score is 0 when the linked bytes are identical (see core.py), including
 * the object's own .rodata (jump tables and strings): the code says where it
 * goes, and it is compared with the image there.
 * Sources whose cc1 output was seen before skip the assembler.
 *
 * Build: make fast   (core.py also does it whenever this file changes)
 */
#define _GNU_SOURCE
#include <ctype.h>
#include <elf.h>
#include <fcntl.h>
#include <pthread.h>
#include <spawn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

#define FAILED 1000000
#define GP 0x4096F0u
extern char **environ;

static const char *cc1, *as, *incdir, *workdir, *keepdir;
static const char *oldas;     /* for `#pragma oldas` files */
static const char *latercc1;  /* for `#pragma cc 991111-01` files */
static unsigned char *image;
static size_t image_size;
static uint32_t vram;

static void *xalloc(void *p, size_t n) {
    p = realloc(p, n ? n : 1);
    if (!p) { fputs("g2score: out of memory\n", stderr); exit(1); }
    return p;
}

/* ---- names and targets ------------------------------------------------- */

#define HSIZE (1 << 17)
struct sym { char *name; uint32_t addr; struct sym *next; };
static struct sym *syms[HSIZE];

static uint64_t fnv(const char *s, size_t n, uint64_t h) {
    for (size_t i = 0; i < n; i++) h = (h ^ (unsigned char)s[i]) * 0x100000001b3ULL;
    return h;
}

static struct sym *find_sym(const char *name) {
    for (struct sym *s = syms[fnv(name, strlen(name), 14695981039346656037ULL) % HSIZE]; s; s = s->next)
        if (!strcmp(s->name, name)) return s;
    return NULL;
}

static void add_sym(const char *name, uint32_t addr) {
    struct sym *s = find_sym(name);
    if (!s) {
        uint64_t h = fnv(name, strlen(name), 14695981039346656037ULL) % HSIZE;
        s = xalloc(NULL, sizeof *s);
        s->name = strdup(name);
        s->next = syms[h];
        syms[h] = s;
    }
    s->addr = addr;
}

struct target { char *name; uint32_t addr; int n; uint32_t *words; struct target *next; };
static struct target *targets;

static struct target *find_target(const char *name) {
    for (struct target *t = targets; t; t = t->next)
        if (!strcmp(t->name, name)) return t;
    return NULL;
}

/* D_XXXXXXXX, func_XXXXXXXX and jtbl_XXXXXXXX carry their address */
static int resolve(const char *name, uint32_t *value) {
    size_t n = strlen(name);
    if ((!strncmp(name, "D_", 2) && n == 10) || (!strncmp(name, "func_", 5) && n == 13) ||
        (!strncmp(name, "jtbl_", 5) && n == 13)) {
        char *end;
        *value = strtoul(name + n - 8, &end, 16);
        if (!*end) return 1;
    }
    struct sym *s = find_sym(name);
    if (s) *value = s->addr;
    return s != NULL;
}

/* ---- scoring ------------------------------------------------------------ */

/* what an instruction is, and its operand fields */
static uint32_t decode(uint32_t w, uint32_t f[4]) {
    uint32_t op = w >> 26, rs = (w >> 21) & 31, rt = (w >> 16) & 31, rd = (w >> 11) & 31,
             sa = (w >> 6) & 31, imm = w & 0xFFFF;
    f[0] = f[1] = f[2] = f[3] = 0;
    if (op == 0) { f[0] = rs; f[1] = rt; f[2] = rd; f[3] = sa; return 0x1000000 | (w & 63); }
    if (op == 1) { f[0] = rs; f[1] = imm; return 0x2000000 | rt; }
    if (op == 2 || op == 3) { f[0] = w & 0x3FFFFFF; return op; }
    if (op == 0x11) {
        if (rs >= 16) { f[0] = rt; f[1] = rd; f[2] = sa; return 0x3000000 | rs << 8 | (w & 63); }
        f[0] = rt; f[1] = rd; f[2] = rs == 8 ? imm : 0;
        return 0x4000000 | rs;
    }
    if (op == 0x10 || op == 0x12 || op == 0x1C) {
        f[0] = rs; f[1] = rt; f[2] = rd; f[3] = sa;
        return 0x5000000 | op << 16 | (op == 0x1C ? sa : rs) << 8 | (w & 63);
    }
    f[0] = rs; f[1] = rt; f[2] = imm;
    return op;
}

static int field_cost(uint32_t a, uint32_t b) {
    uint32_t x[4], y[4];
    decode(a, x);
    decode(b, y);
    int n = 0;
    for (int i = 0; i < 4; i++) n += x[i] != y[i];
    /* a moved stack slot: same instruction off the stack pointer */
    if (n == 1 && x[2] != y[2] && x[0] == 29 && (a >> 26) >= 0x20) return 1;
    return 5 * (n ? n : 1);
}

/* The score of a[n] against the disc's b[m]; if `map` is given, map[i] is set
 * to the index in b that a[i] lines up with, or -1. */
static int score_words(const uint32_t *a, int n, const uint32_t *b, int m, int *map) {
    if (map)
        for (int i = 0; i < n; i++) map[i] = -1;
    while (n && !a[n - 1]) n--;
    while (m && !b[m - 1]) m--;
    int pre = 0;
    while (pre < n && pre < m && a[pre] == b[pre]) {
        if (map) map[pre] = pre;
        pre++;
    }
    a += pre; b += pre; n -= pre; m -= pre;
    while (n && m && a[n - 1] == b[m - 1]) {
        if (map) map[pre + n - 1] = pre + m - 1;
        n--, m--;
    }
    if (!n && !m) return 0;
    if ((long)n * m > 30000000L) return FAILED - 1;

    uint32_t *ka = xalloc(NULL, (n + m) * sizeof *ka), *kb = ka + n, f[4];
    for (int i = 0; i < n; i++) ka[i] = decode(a[i], f);
    for (int j = 0; j < m; j++) kb[j] = decode(b[j], f);

    /* weighted LCS: align instructions of one kind, preferring equal operands */
    int32_t *dp = xalloc(NULL, (size_t)(n + 1) * (m + 1) * sizeof *dp);
    for (int i = 0; i <= n; i++) dp[(size_t)i * (m + 1) + m] = 0;
    for (int j = 0; j <= m; j++) dp[(size_t)n * (m + 1) + j] = 0;
    for (int i = n - 1; i >= 0; i--)
        for (int j = m - 1; j >= 0; j--) {
            int32_t *c = dp + (size_t)i * (m + 1) + j;
            int32_t best = c[m + 1] > c[1] ? c[m + 1] : c[1];
            if (ka[i] == kb[j]) {
                int32_t v = c[m + 2] + 100 - (a[i] == b[j] ? 0 : field_cost(a[i], b[j]));
                if (v > best) best = v;
            }
            *c = best;
        }

    uint32_t *removed = xalloc(NULL, (n + m) * sizeof *removed), *added = removed + n;
    int nr = 0, na = 0, score = 0, i = 0, j = 0;
    while (i < n || j < m) {
        int32_t *c = dp + (size_t)i * (m + 1) + j;
        if (i < n && j < m && ka[i] == kb[j] &&
            *c == c[m + 2] + 100 - (a[i] == b[j] ? 0 : field_cost(a[i], b[j]))) {
            if (a[i] != b[j]) score += field_cost(a[i], b[j]);
            if (map) map[pre + i] = pre + j;
            i++, j++;
        } else if (i < n && (j == m || *c == c[m + 1])) removed[nr++] = a[i++];
        else added[na++] = b[j++];
    }
    /* the same instruction elsewhere is a reorder, not a deletion and insertion */
    int left = 0;
    for (int r = 0; r < nr; r++) {
        int k = 0;
        while (k < na && added[k] != removed[r]) k++;
        if (k < na) { added[k] = added[--na]; score += 60; }
        else left++;
    }
    score += 100 * (left > na ? left : na) + 20 * (left < na ? left : na);
    free(ka); free(dp); free(removed);
    return score;
}

/* ---- objects ------------------------------------------------------------ */

struct result { char *func; int score; char *notes; int n; uint32_t *words; };

static uint32_t le32(const unsigned char *p) { uint32_t v; memcpy(&v, p, 4); return v; }

static int is_data(const char *name) {
    static const char *const data[] = {".data", ".sdata", ".lit4", ".lit8", ".sbss", ".bss"};
    for (size_t i = 0; i < sizeof data / sizeof *data; i++)
        if (!strcmp(name, data[i])) return 1;
    return 0;
}

static void append(char **s, const char *fmt, const char *arg) {
    char *add, *joined;
    if (asprintf(&add, fmt, arg) < 0 || asprintf(&joined, "%s%s", *s ? *s : "", add) < 0) exit(1);
    free(add);
    free(*s);
    *s = joined;
}

struct object {
    const unsigned char *text, *rodata;
    size_t textsize, rodatasize, nsym, nrel, nrorel;
    const Elf32_Sym *symtab;
    const char *strtab, *shstr;
    const Elf32_Shdr *sh;
    const Elf32_Rel *rel, *rorel;
    char *own;      /* data sections that can't be compared */
};

static int parse(const unsigned char *o, size_t size, struct object *ob) {
    memset(ob, 0, sizeof *ob);
    if (size < sizeof(Elf32_Ehdr)) return 0;
    const Elf32_Ehdr *eh = (const void *)o;
    ob->sh = (const void *)(o + eh->e_shoff);
    ob->shstr = (const char *)o + ob->sh[eh->e_shstrndx].sh_offset;
    for (int i = 0; i < eh->e_shnum; i++) {
        const Elf32_Shdr *sh = &ob->sh[i];
        const char *name = ob->shstr + sh->sh_name;
        const void *data = o + sh->sh_offset;
        if (!strcmp(name, ".text")) ob->text = data, ob->textsize = sh->sh_size;
        else if (!strcmp(name, ".rodata")) ob->rodata = data, ob->rodatasize = sh->sh_size;
        else if (!strcmp(name, ".rel.text")) ob->rel = data, ob->nrel = sh->sh_size / sizeof *ob->rel;
        else if (!strcmp(name, ".rel.rodata")) ob->rorel = data, ob->nrorel = sh->sh_size / sizeof *ob->rorel;
        else if (is_data(name) && sh->sh_size) append(&ob->own, " %s", name);
        if (sh->sh_type == SHT_SYMTAB) {
            ob->symtab = data;
            ob->nsym = sh->sh_size / sizeof *ob->symtab;
            ob->strtab = (const char *)o + ob->sh[sh->sh_link].sh_offset;
        }
    }
    return ob->text != NULL && ob->symtab != NULL;
}

static const char *symbol_name(const struct object *ob, uint32_t index) {
    const Elf32_Sym *s = &ob->symtab[index];
    return ELF32_ST_TYPE(s->st_info) == STT_SECTION ? ob->shstr + ob->sh[s->st_shndx].sh_name
                                                    : ob->strtab + s->st_name;
}

static const Elf32_Sym *function(const struct object *ob, const char *name) {
    for (size_t i = 0; i < ob->nsym; i++) {
        const Elf32_Sym *s = &ob->symtab[i];
        if (ELF32_ST_TYPE(s->st_info) == STT_FUNC && s->st_shndx && s->st_size &&
            !strcmp(ob->strtab + s->st_name, name) && s->st_value + s->st_size <= ob->textsize)
            return s;
    }
    return NULL;
}

/* the LO16 paired with the HI16 at relocation i, as a .text offset; -1 if none */
static long paired_low(const struct object *ob, size_t i) {
    for (size_t j = i + 1; j < ob->nrel; j++)
        if (ELF32_R_TYPE(ob->rel[j].r_info) == R_MIPS_LO16 &&
            ELF32_R_SYM(ob->rel[j].r_info) == ELF32_R_SYM(ob->rel[i].r_info))
            return ob->rel[j].r_offset;
    return -1;
}

/* Where the disc's code says the object's .rodata starts: the value most of
 * the references to it, in the functions compared, imply. */
static int rodata_base(const struct object *ob, char **funcs, int nfunc, uint32_t *base) {
    uint32_t found[32];
    int votes[32], n = 0;
    for (int fi = 0; fi < nfunc; fi++) {
        struct target *t = find_target(funcs[fi]);
        const Elf32_Sym *fn = function(ob, funcs[fi]);
        if (!t || !fn) continue;
        uint32_t at = fn->st_value;
        int words = fn->st_size / 4, *map = NULL;
        for (size_t i = 0; i < ob->nrel; i++) {
            uint32_t offset = ob->rel[i].r_offset;
            if (ELF32_R_TYPE(ob->rel[i].r_info) != R_MIPS_HI16 || offset < at || offset >= at + 4u * words) continue;
            long low = paired_low(ob, i);
            if (low < 0 || strcmp(symbol_name(ob, ELF32_R_SYM(ob->rel[i].r_info)), ".rodata")) continue;
            if (!map) {
                map = xalloc(NULL, words * sizeof *map);
                uint32_t *ours = xalloc(NULL, words * 4);
                memcpy(ours, ob->text + at, words * 4);
                score_words(ours, words, t->words, t->n, map);
                free(ours);
            }
            int h = map[(offset - at) / 4], l = low >= (long)at && low < (long)at + 4 * words ? map[(low - at) / 4] : -1;
            if (h < 0 || l < 0) continue;
            uint32_t ours = ((le32(ob->text + offset) & 0xFFFF) << 16) + (int16_t)(le32(ob->text + low) & 0xFFFF);
            uint32_t disc = ((t->words[h] & 0xFFFF) << 16) + (int16_t)(t->words[l] & 0xFFFF);
            int k = 0;
            while (k < n && found[k] != disc - ours) k++;
            if (k == n && n < 32) found[n] = disc - ours, votes[n++] = 0;
            if (k < n) votes[k]++;
        }
        free(map);
    }
    int best = -1;
    for (int k = 0; k < n; k++)
        if (best < 0 || votes[k] > votes[best]) best = k;
    if (best >= 0) *base = found[best];
    return best >= 0;
}

/* words of .rodata that are not the disc's at `base`, jump tables relocated */
static int rodata_differs(const struct object *ob, uint32_t base, char **funcs, int nfunc) {
    unsigned char *data = xalloc(NULL, ob->rodatasize);
    memcpy(data, ob->rodata, ob->rodatasize);
    for (size_t i = 0; i < ob->nrorel; i++) {
        uint32_t offset = ob->rorel[i].r_offset, addend = le32(data + offset), value = 0;
        /* the function the target is in gives .text its address */
        for (size_t s = 0; s < ob->nsym; s++) {
            const Elf32_Sym *fn = &ob->symtab[s];
            uint32_t address;
            if (ELF32_ST_TYPE(fn->st_info) == STT_FUNC && fn->st_shndx && addend >= fn->st_value &&
                addend < fn->st_value + fn->st_size && resolve(ob->strtab + fn->st_name, &address)) {
                value = address - fn->st_value + addend;
                break;
            }
        }
        memcpy(data + offset, &value, 4);
    }
    int differs = 0;
    for (size_t o = 0; o < ob->rodatasize; o += 4) {
        size_t n = ob->rodatasize - o < 4 ? ob->rodatasize - o : 4;
        uint64_t at = (uint64_t)base - vram + o;
        if (at + n > image_size || memcmp(data + o, image + at, n)) differs++;
    }
    free(data);
    (void)funcs; (void)nfunc;
    return differs;
}

static void compare(const struct object *ob, int have_base, uint32_t base, struct result *r) {
    struct target *t = find_target(r->func);
    r->score = FAILED;
    if (!t) { append(&r->notes, "%s", "no original code known"); return; }
    const Elf32_Sym *fn = function(ob, r->func);
    if (!fn) { append(&r->notes, "%s", "not defined by the source"); return; }
    uint32_t at = fn->st_value, address = t->addr;
    int n = fn->st_size / 4;
    uint32_t *words = xalloc(NULL, n * 4), *mask = xalloc(NULL, n * 4);
    memcpy(words, ob->text + at, n * 4);
    memset(mask, 0xFF, n * 4);
    int unknown = 0;
    for (size_t i = 0; i < ob->nrel; i++) {
        uint32_t offset = ob->rel[i].r_offset, type = ELF32_R_TYPE(ob->rel[i].r_info);
        if (offset < at || offset >= at + 4u * n) continue;
        const char *symbol = symbol_name(ob, ELF32_R_SYM(ob->rel[i].r_info));
        uint32_t k = (offset - at) / 4, value = 0, field = words[k] & 0xFFFF;
        int known = 1;
        int32_t addend = 0;
        if (!strcmp(symbol, ".text")) value = address - at;
        else if (!strcmp(symbol, ".rodata")) value = base, known = have_base;
        else {
            /* a name can mean another address inside one function: "S f/name" */
            char local[256];
            snprintf(local, sizeof local, "%s/%s", r->func, symbol);
            struct sym *own = find_sym(local);
            if (own) value = own->addr;
            else known = resolve(symbol, &value);
        }
        if (type == R_MIPS_HI16) {
            long low = paired_low(ob, i);
            if (low >= 0) addend = (field << 16) + (int16_t)(le32(ob->text + low) & 0xFFFF);
            known = known && low >= 0;
        }
        if (type != R_MIPS_26 && type != R_MIPS_HI16 && type != R_MIPS_LO16 && type != R_MIPS_GPREL16) known = 0;
        if (!known) {
            mask[k] = type == R_MIPS_26 ? 0xFC000000 : 0xFFFF0000;
            if (strcmp(symbol, ".rodata") && !unknown++) append(&r->notes, "unknown address for %s; ", symbol);
        } else if (type == R_MIPS_26) {
            uint32_t to = ((words[k] & 0x3FFFFFF) << 2) + value;
            words[k] = (words[k] & 0xFC000000) | ((to >> 2) & 0x3FFFFFF);
        } else if (type == R_MIPS_LO16)
            words[k] = (words[k] & 0xFFFF0000) | ((value + (int16_t)field) & 0xFFFF);
        else if (type == R_MIPS_HI16)
            words[k] = (words[k] & 0xFFFF0000) | (((value + addend + 0x8000) >> 16) & 0xFFFF);
        else
            words[k] = (words[k] & 0xFFFF0000) | ((value + (int16_t)field - GP) & 0xFFFF);
    }
    uint32_t *theirs = xalloc(NULL, t->n * 4);
    for (int i = 0; i < t->n; i++) theirs[i] = t->words[i] & (i < n ? mask[i] : 0xFFFFFFFF);
    for (int i = 0; i < n; i++) words[i] &= mask[i];
    r->score = score_words(words, n, theirs, t->n, NULL);
    if (ob->rodatasize) {
        if (!have_base) append(&r->notes, "%s", "nothing in the code says where its .rodata goes; ");
        else {
            int differs = rodata_differs(ob, base, &r->func, 1);
            if (differs) {
                char where[64];
                snprintf(where, sizeof where, "%d words from %#x", differs, base);
                append(&r->notes, ".rodata differs (%s); ", where);
                r->score += 5 * differs;
            }
        }
    }
    if (ob->own) append(&r->notes, "has data of its own (%s), which is not compared", ob->own + 1);
    if (r->notes && !r->score) r->score = 1;
    r->words = words;
    r->n = n;
    free(mask); free(theirs);
}

/* The register an mtc1 (its second operand) or mfc1 (its first) line writes,
 * copied to `reg`; false for any other line. */
static int moved_register(const char *line, size_t n, char reg[8]) {
    const char *p;
    if (n > 6 && !strncmp(line, "\tmfc1\t$", 7)) {
        p = line + 6;
    } else if (n > 6 && !strncmp(line, "\tmtc1\t$", 7)) {
        p = memchr(line + 6, ',', n - 6);
        if (!p || p[1] != '$') return 0;
        p++;
    } else {
        return 0;
    }
    size_t k = 1;
    while (p + k < line + n && k < 7 && (isalnum((unsigned char)p[k]) || p[k] == '_')) k++;
    memcpy(reg, p, k);
    reg[k] = 0;
    return k > 1;
}

/* Whether the instruction line at `line` mentions the register. */
static int uses_register(const char *line, const char *stop, const char *reg) {
    size_t k = strlen(reg);
    if (line + 2 > stop || line[0] != '\t' || !islower((unsigned char)line[1])) return 0;
    for (const char *p = line + 1; p + k <= stop && *p != '\n' && *p != '#'; p++)
        if (!strncmp(p, reg, k) && (p + k == stop || (!isalnum((unsigned char)p[k]) && p[k] != '_')))
            return 1;
    return 0;
}

/* Whether `line` starts labels, then a noreorder block led by a bc1 branch. */
static int labelled_bc1(const char *line, const char *stop) {
    int labels = 0;
    while (stop - line > 2 && !strncmp(line, "$L", 2)) {
        const char *end = memchr(line, '\n', stop - line);
        if (!end || end[-1] != ':') return 0;
        line = end + 1;
        labels++;
    }
    if (!labels || stop - line < 16 || strncmp(line, "\t.set\tnoreorder\n", 16)) return 0;
    line += 16;
    if (stop - line >= 14 && !strncmp(line, "\t.set\tnomacro\n", 14)) line += 14;
    return stop - line >= 4 && !strncmp(line, "\tbc1", 4);
}

/* gcc leaves the nop a float compare or a move to or from the coprocessor
 * needs to its assembler, which ee-as does not add in front of a branch whose
 * delay slot gcc has filled: hazard_nops() of tools/compile.py, which
 * tools/fast/selftest.py holds this to. Frees `text`; returns the new text and
 * its length. */
static char *hazard_nops(char *text, size_t *len) {
    /* a move gains at most a "\tnop\n", less than its own line */
    char *out = xalloc(NULL, 2 * *len + 1), *at = out;
    int compared = 0;
    for (const char *line = text, *stop = text + *len; line < stop;) {
        const char *end = memchr(line, '\n', stop - line);
        end = end ? end + 1 : stop;
        size_t n = end - line;
        if (compared && !strncmp(line, "\t#nop\n", 6) && !strncmp(end, "\t.set\tnoreorder\n", 16)) {
            memcpy(at, "\tnop\n", 5);
            at += 5;
        } else {
            memcpy(at, line, n);
            at += n;
        }
        compared = 0;
        if (n > 3 && !strncmp(line, "\tc.", 3)) {
            const char *dot = memchr(line + 3, '.', n - 3);
            compared = dot && !strncmp(dot, ".s\t", 3);
        }
        /* gcc says nothing where a label stands between the compare and its branch */
        if (compared && labelled_bc1(end, stop)) {
            memcpy(at, "\tnop\n", 5);
            at += 5;
            compared = 0;
        }
        char reg[8];
        if (moved_register(line, n, reg)) {
            const char *next = end;
            if (stop - next >= 6 && !strncmp(next, "\t#nop\n", 6)) next += 6;
            if (stop - next >= 16 && !strncmp(next, "\t.set\tnoreorder\n", 16)) {
                const char *branch = next + 16;
                if (stop - branch >= 14 && !strncmp(branch, "\t.set\tnomacro\n", 14)) branch += 14;
                if (uses_register(branch, stop, reg)) {
                    memcpy(at, "\tnop\n", 5);
                    at += 5;
                    end = next;
                }
            }
        }
        line = end;
    }
    *at = 0;
    *len = at - out;
    free(text);
    return out;
}

/* The original assembler leaves a branch after a double loaded from memory
 * (li.d of a value with low bits set) with an empty delay slot; this one moves
 * the load into it (compile.py does the same). Returns the new text. */
static char *double_then_branch(char *text, size_t *len) {
    if (!strstr(text, "\tli.d\t")) return text;
    char *out = NULL;
    size_t size = 0;
    FILE *f = open_memstream(&out, &size);
    if (!f) return text;
    const char *end = text + *len;
    for (const char *line = text; line < end;) {
        const char *next = memchr(line, '\n', end - line);
        next = next ? next + 1 : end;
        const char *after = next < end ? memchr(next, '\n', end - next) : NULL;
        const char *comma;
        union { double d; uint64_t u; } value;
        if (after && !strncmp(line, "\tli.d\t$", 7) && !strncmp(next, "\tb\t", 3) &&
            (comma = memchr(line, ',', next - line)) && (value.d = strtod(comma + 1, NULL), (uint32_t)value.u)) {
            fputs("\t.set\tnoreorder\n", f);
            fwrite(line, 1, after + 1 - line, f);
            fputs("\tnop\n\t.set\treorder\n", f);
            line = after + 1;
            continue;
        }
        fwrite(line, 1, next - line, f);
        line = next;
    }
    fclose(f);
    free(text);
    *len = size;
    return out;
}

static int is_divide(const char *line) {
    return !strncmp(line, "\tdiv.s\t", 7) || !strncmp(line, "\tsqrt.s\t", 8) || !strncmp(line, "\trsqrt.s\t", 9);
}

/* The float instructions never in a delay slot: divides and conversions. */
static int no_slot(const char *line) {
    return is_divide(line) || !strncmp(line, "\tcvt.s.w\t", 9) || !strncmp(line, "\tcvt.w.s\t", 9) ||
           !strncmp(line, "\ttrunc.w.s\t", 11);
}

/* A jump or branch line; with `likely` false, not one that annuls its slot. */
static int is_branch(const char *line, int likely) {
    static const char *const annuls[] = {"bc1fl", "bc1tl", "beql", "bnel", "blezl", "bgtzl", "bltzl", "bgezl"};
    if (line[0] != '\t' || (line[1] != 'j' && line[1] != 'b') || !strncmp(line, "\tbreak\t", 7)) return 0;
    const char *tab = line + 1;
    while (*tab && *tab != '\t' && *tab != '\n') tab++;
    if (*tab != '\t') return 0;
    size_t n = tab - line - 1;
    if (line[1] == 'j') return (n == 1) || (n == 2 && line[2] == 'r') || (n == 3 && !strncmp(line + 2, "al", 2)) ||
                               (n == 4 && !strncmp(line + 2, "alr", 3));
    for (size_t i = 0; !likely && i < sizeof annuls / sizeof *annuls; i++)
        if (strlen(annuls[i]) == n && !strncmp(line + 1, annuls[i], n)) return 0;
    return 1;
}

/* What the original assembler never had in a branch delay slot, and the two
 * nops in front of every float divide and square root: slot_rules() and
 * divide_nops() of tools/compile.py. Returns the new text. */
static char *slot_rules(char *text, size_t *len, int later) {
    static const char open[] = "\t.set\tnoreorder\n\t.set\tnomacro\n";
    static const char unmark[] = "\t#.set\tnovolatile\n";
    char *out = NULL;
    size_t size = 0;
    FILE *f = open_memstream(&out, &size);
    if (!f) return text;
    const char *end = text + *len;
    int stays = 0, ei = 0; /* the line before must not move into a slot; was an ei */
    for (const char *line = text; line < end;) {
        const char *next = memchr(line, '\n', end - line);
        next = next ? next + 1 : end;
        if (!strncmp(line, open, sizeof open - 1)) {
            const char *branch = line + sizeof open - 1;
            const char *slot = branch < end ? memchr(branch, '\n', end - branch) : NULL;
            const char *after = slot ? memchr(slot + 1, '\n', end - slot - 1) : NULL;
            if (after && is_branch(branch, 0) && no_slot(slot + 1)) {
                if (!later && is_divide(slot + 1)) fputs("\tnop\n\tnop\n", f);
                fwrite(slot + 1, 1, after - slot, f);
                fwrite(line, 1, slot + 1 - line, f);
                fputs("\tnop\n", f);
                line = after + 1;
                stays = ei = 0;
                continue;
            }
        }
        if (!later && is_divide(line)) fputs("\tnop\n\tnop\n", f);
        if (stays && is_branch(line, 1)) {
            fputs("\t.set\tnoreorder\n", f);
            fwrite(line, 1, next - line, f);
            fputs("\tnop\n\t.set\treorder\n", f);
        } else {
            fwrite(line, 1, next - line, f);
        }
        stays = no_slot(line) || !strncmp(line, unmark, sizeof unmark - 1) ||
                (ei && !strncmp(line + strspn(line, " \t"), "#NO_APP\n", 8));
        ei = !strncmp(line, "\tei\n", 4);
        line = next;
    }
    fclose(f);
    free(text);
    *len = size;
    return out;
}

/* The instruction that reads what an mtc1 just wrote stays in front of the
 * return (compile.py's slot_rules()). Returns the new text. */
static char *return_after_mtc1(char *text, size_t *len) {
    char *out = NULL;
    size_t size = 0;
    FILE *f = open_memstream(&out, &size);
    if (!f) return text;
    const char *end = text + *len;
    char reg[8], moved[8] = "";
    for (const char *line = text; line < end;) {
        const char *next = memchr(line, '\n', end - line);
        next = next ? next + 1 : end;
        size_t n = next - line;
        if (*moved && n == 6 && !strncmp(line, "\t#nop\n", 6)) {
            fwrite(line, 1, n, f);
            line = next;
            continue;
        }
        if (*moved && uses_register(line, end, moved) && end - next >= 7 && !strncmp(next, "\tj\t$31\n", 7)) {
            fwrite(line, 1, n, f);
            fputs("\t.set\tnoreorder\n\tj\t$31\n\tnop\n\t.set\treorder\n", f);
            line = next + 7;
            *moved = 0;
            continue;
        }
        fwrite(line, 1, n, f);
        *moved = 0;
        if (!strncmp(line, "\tmtc1\t$", 7) && moved_register(line, n, reg) && reg[1] == 'f') strcpy(moved, reg);
        line = next;
    }
    fclose(f);
    free(text);
    *len = size;
    return out;
}

/* All of compile.py's fixups(). */
static char *fixups(char *text, size_t *len, int later) {
    text = hazard_nops(text, len);
    text = slot_rules(text, len, later);
    text = return_after_mtc1(text, len);
    return double_then_branch(text, len);
}

/* Jump tables are 16-aligned in the original files; in a piece of .rodata that
 * starts `skew` bytes past such a boundary they pad differently (compile.py
 * does the same). Returns 0 if there is nothing to change. */
static int align_tables(const char *path, const char *text, size_t len, int skew) {
    const char *first = memmem(text, len, "\t.rdata\n", 8);
    if (!first || !memmem(text, len, "\t.align\t4\n", 10)) return 0;
    FILE *f = fopen(path, "wb");
    if (!f) return 0;
    int labelled = 0;
    for (const char *line = text; line < text + len;) {
        const char *end = memchr(line, '\n', text + len - line);
        end = end ? end + 1 : text + len;
        if (!strncmp(line, "\t.align\t4\n", 10))
            fprintf(f, "\t.align\t2\n\t.space\t(0-(%d+.-$Lrodata_start))&15\n", skew);
        else
            fwrite(line, 1, end - line, f);
        if (!labelled && !strncmp(line, "\t.rdata\n", 8)) fputs("$Lrodata_start:\n", f), labelled = 1;
        line = end;
    }
    fclose(f);
    return 1;
}

/* ---- jobs ---------------------------------------------------------------- */

struct job { long id; int g, nosched, nfunc; char **funcs; char *src; size_t len; struct job *next; };
static struct job *head, *tail;
static int done, queued, maxqueue;
static pthread_mutex_t qlock = PTHREAD_MUTEX_INITIALIZER, olock = PTHREAD_MUTEX_INITIALIZER,
                       clock_ = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t qready = PTHREAD_COND_INITIALIZER, qspace = PTHREAD_COND_INITIALIZER;

/* cc1 output already seen, for one function set */
struct seen { uint64_t key; int nfunc; struct result *results; struct seen *next; };
static struct seen *cache[HSIZE];
static long cached;

static char *read_file(const char *path, size_t *len) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    rewind(f);
    char *data = xalloc(NULL, n + 1);
    if (fread(data, 1, n, f) != (size_t)n) n = 0;
    fclose(f);
    data[n] = 0;
    if (len) *len = n;
    return data;
}

/* -F: the assembly fix-ups alone, stdin to stdout, for the self-test */
static int fix_stdin(void) {
    size_t len = 0, cap = 1 << 16, got;
    char *text = xalloc(NULL, cap);
    while ((got = fread(text + len, 1, cap - len - 1, stdin)) > 0)
        if ((len += got) + 1 == cap) text = xalloc(text, cap *= 2);
    text[len] = 0;
    text = fixups(text, &len, 0);
    fwrite(text, 1, len, stdout);
    free(text);
    return 0;
}

static int run(const char *path, char *const argv[], const char *errfile) {
    posix_spawn_file_actions_t acts;
    posix_spawn_file_actions_init(&acts);
    posix_spawn_file_actions_addopen(&acts, 0, "/dev/null", O_RDONLY, 0);
    posix_spawn_file_actions_addopen(&acts, 1, "/dev/null", O_WRONLY, 0);
    posix_spawn_file_actions_addopen(&acts, 2, errfile, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    pid_t pid;
    int status, err = posix_spawn(&pid, path, &acts, NULL, argv, environ);
    posix_spawn_file_actions_destroy(&acts);
    if (err) return -1;
    /* a compiler stuck on a mangled candidate must not stop the search */
    struct rlimit limit = {10, 10};
    prlimit(pid, RLIMIT_CPU, &limit, NULL);
    if (waitpid(pid, &status, 0) < 0) return -1;
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

static const char *const defines[] = {
    "-lang-c", "-quiet", "-undef", "-D__GNUC__=2", "-D__GNUC_MINOR__=9", "-Dmips", "-DMIPSEL", "-DR5900",
    "-D_mips", "-D_MIPSEL", "-D_R5900", "-D__mips__", "-D__MIPSEL__", "-D__R5900__", "-D___mips__", "-D__mips",
    "-D__MIPSEL", "-D__R5900", "-D___mips", "-D__OPTIMIZE__", "-D__LANGUAGE_C", "-D_LANGUAGE_C",
    "-DLANGUAGE_C", "-D__SIZE_TYPE__=unsigned int", "-D__PTRDIFF_TYPE__=int",
    "-D__LONG_MAX__=9223372036854775807L", "-U__mips", "-D__mips=3", "-D__mips64", "-D__mips_eabi",
    "-D__mips_single_float"};
#define NDEF (sizeof defines / sizeof *defines)

static void emit(long id, const struct result *r) {
    pthread_mutex_lock(&olock);
    printf("R %ld %s %d\t%s\t", id, r->func, r->score, r->notes ? r->notes : "");
    for (int i = 0; i < r->n; i++) printf("%x ", r->words[i]);
    putchar('\n');
    fflush(stdout);
    pthread_mutex_unlock(&olock);
}

static void fail(struct job *j, const char *message) {
    char *text = strdup(message ? message : "compile failed");
    /* errors, not warnings, on one line */
    char *out = NULL, *save = NULL;
    int lines = 0;
    for (char *line = strtok_r(text, "\n", &save); line && lines < 5; line = strtok_r(NULL, "\n", &save)) {
        if (strstr(line, "warning")) continue;
        for (char *c = line; *c; c++)
            if (*c == '\t') *c = ' ';
        append(&out, lines++ ? " | %s" : "%s", line);
    }
    for (int i = 0; i < j->nfunc; i++) {
        struct result r = {j->funcs[i], FAILED, out ? out : "compile failed", 0, NULL};
        emit(j->id, &r);
    }
    free(out);
    free(text);
}

static void process(struct job *j, int worker) {
    char c[512], s[512], o[512], e[512], g[16];
    snprintf(c, sizeof c, "%s/w%d.c", workdir, worker);
    snprintf(s, sizeof s, "%s/w%d.s", workdir, worker);
    snprintf(o, sizeof o, "%s/w%d.o", workdir, worker);
    snprintf(e, sizeof e, "%s/w%d.err", workdir, worker);
    snprintf(g, sizeof g, "-G%d", j->g);
    FILE *f = fopen(c, "wb");
    if (!f || fwrite(j->src, 1, j->len, f) != j->len) { perror(c); exit(1); }
    fclose(f);
    unlink(s);

    char *argv[NDEF + 16];
    int n = 0;
    argv[n++] = (char *)(j->nosched & 8 && latercc1 ? latercc1 : cc1);
    argv[n++] = c;
    argv[n++] = g;
    for (size_t i = 0; i < NDEF; i++) argv[n++] = (char *)defines[i];
    argv[n++] = "-I";
    argv[n++] = (char *)incdir;
    argv[n++] = j->nosched & 2 ? "-O0" : "-O2";
    if (j->nosched & 1) argv[n++] = "-fno-schedule-insns";
    if (j->nosched & 16) argv[n++] = "-fno-builtin";
    argv[n++] = "-o";
    argv[n++] = s;
    argv[n] = NULL;
    if (run(argv[0], argv, e)) {
        char *message = read_file(e, NULL);
        fail(j, message);
        free(message);
        return;
    }

    size_t len = 0;
    char *asmtext = read_file(s, &len);
    if (!asmtext) { fail(j, "no assembly"); return; }
    asmtext = fixups(asmtext, &len, j->nosched & 8);
    FILE *fixed = fopen(s, "wb");
    if (!fixed || fwrite(asmtext, 1, len, fixed) != len) { perror(s); exit(1); }
    fclose(fixed);
    uint64_t key = fnv(g, strlen(g), 14695981039346656037ULL);
    /* the same assembly makes another object with another assembler */
    key = fnv((char *)&j->nosched, sizeof j->nosched, key);
    for (int i = 0; i < j->nfunc; i++) key = fnv(j->funcs[i], strlen(j->funcs[i]) + 1, key);
    for (char *line = asmtext; line < asmtext + len;) {
        char *end = memchr(line, '\n', asmtext + len - line);
        end = end ? end + 1 : asmtext + len;
        if (strncmp(line, "\t.file", 6)) key = fnv(line, end - line, key);
        line = end;
    }

    pthread_mutex_lock(&clock_);
    struct seen *hit = cache[key % HSIZE];
    while (hit && hit->key != key) hit = hit->next;
    pthread_mutex_unlock(&clock_);
    if (hit) {
        for (int i = 0; i < hit->nfunc; i++) emit(j->id, &hit->results[i]);
        free(asmtext);
        return;
    }

    /* built without optimisation, the original was assembled for debugging,
     * which leaves delay slots empty */
    char *aargv[] = {(char *)(j->nosched & 4 && oldas ? oldas : as), "-EL", "-mcpu=r5900", "-mabi=eabi", g, s, "-o", o, j->nosched & 2 ? "-g" : NULL, NULL};
    unsigned char *obj = NULL;
    struct object ob = {0};
    size_t osize = 0;
    uint32_t base = 0;
    int have_base = 0;
    for (int pass = 0; pass < 2; pass++) {
        unlink(o);
        if (run(aargv[0], aargv, e)) {
            char *message = read_file(e, NULL);
            fail(j, message);
            free(message);
            goto out;
        }
        free(obj);
        free(ob.own);
        obj = (unsigned char *)read_file(o, &osize);
        if (!obj || !parse(obj, osize, &ob)) { fail(j, "no object"); goto out; }
        have_base = ob.rodatasize && rodata_base(&ob, j->funcs, j->nfunc, &base);
        if (pass || !have_base || !(base % 16) || !align_tables(s, asmtext, len, base % 16)) break;
    }
    if (keepdir) {
        char kept[600];
        snprintf(kept, sizeof kept, "%s/%ld.o", keepdir, j->id);
        FILE *k = fopen(kept, "wb");
        if (!k || fwrite(obj, 1, osize, k) != osize) { perror(kept); exit(1); }
        fclose(k);
    }
    struct result *results = xalloc(NULL, j->nfunc * sizeof *results);
    for (int i = 0; i < j->nfunc; i++) {
        results[i] = (struct result){strdup(j->funcs[i]), FAILED, NULL, 0, NULL};
        compare(&ob, have_base, base, &results[i]);
        emit(j->id, &results[i]);
    }
    pthread_mutex_lock(&clock_);
    /* a table's place comes from the code, which the key covers */
    if (cached < 200000) {
        struct seen *x = xalloc(NULL, sizeof *x);
        *x = (struct seen){key, j->nfunc, results, cache[key % HSIZE]};
        cache[key % HSIZE] = x;
        cached++;
    }
    pthread_mutex_unlock(&clock_);
out:
    free(obj);
    free(ob.own);
    free(asmtext);
}

static void *worker(void *arg) {
    int number = (intptr_t)arg;
    for (;;) {
        pthread_mutex_lock(&qlock);
        while (!head && !done) pthread_cond_wait(&qready, &qlock);
        struct job *j = head;
        if (j) {
            head = j->next;
            if (!head) tail = NULL;
            queued--;
            pthread_cond_signal(&qspace);
        }
        pthread_mutex_unlock(&qlock);
        if (!j) return NULL;
        process(j, number);
        for (int i = 0; i < j->nfunc; i++) free(j->funcs[i]);
        free(j->funcs);
        free(j->src);
        free(j);
    }
}

int main(int argc, char **argv) {
    int threads = 1, opt;
    const char *image_path = NULL;
    while ((opt = getopt(argc, argv, "j:I:w:c:C:a:A:i:v:k:F")) != -1) {
        if (opt == 'F') return fix_stdin();
        else if (opt == 'k') keepdir = optarg;
        else if (opt == 'j') threads = atoi(optarg);
        else if (opt == 'I') incdir = optarg;
        else if (opt == 'w') workdir = optarg;
        else if (opt == 'c') cc1 = optarg;
        else if (opt == 'a') as = optarg;
        else if (opt == 'A') oldas = optarg;
        else if (opt == 'C') latercc1 = optarg;
        else if (opt == 'i') image_path = optarg;
        else if (opt == 'v') vram = strtoul(optarg, NULL, 16);
    }
    if (image_path) image = (unsigned char *)read_file(image_path, &image_size);
    if (!incdir || !workdir || !cc1 || !as || !image || threads < 1) {
        fputs("usage: g2score -j N -I include -w workdir -c cc1 [-C later-cc1] -a ee-as [-A old-as] -i image -v vram\n", stderr);
        return 2;
    }
    maxqueue = 4 * threads;
    pthread_t *t = xalloc(NULL, threads * sizeof *t);
    int started = 0;
    char *line = NULL;
    size_t cap = 0;
    while (getline(&line, &cap, stdin) > 0) {
        char *save = NULL, *kind = strtok_r(line, " \n", &save);
        if (!kind) continue;
        if (*kind == 'S' || *kind == 'T') {
            char *name = strtok_r(NULL, " \n", &save), *addr = strtok_r(NULL, " \n", &save);
            if (!addr) continue;
            if (*kind == 'S') { add_sym(name, strtoul(addr, NULL, 16)); continue; }
            /* targets must all arrive before the first job that uses them */
            if (find_target(name)) continue;
            struct target *x = xalloc(NULL, sizeof *x);
            x->name = strdup(name);
            x->addr = strtoul(addr, NULL, 16);
            x->n = atoi(strtok_r(NULL, " \n", &save));
            x->words = xalloc(NULL, x->n * 4);
            for (int i = 0; i < x->n; i++) x->words[i] = strtoul(strtok_r(NULL, " \n", &save), NULL, 16);
            x->next = targets;
            __atomic_store_n(&targets, x, __ATOMIC_RELEASE);
        } else if (*kind == 'J') {
            struct job *j = xalloc(NULL, sizeof *j);
            memset(j, 0, sizeof *j);
            j->id = atol(strtok_r(NULL, " \n", &save));
            j->g = atoi(strtok_r(NULL, " \n", &save));
            j->nosched = atoi(strtok_r(NULL, " \n", &save));
            j->len = atol(strtok_r(NULL, " \n", &save));
            for (char *fn; (fn = strtok_r(NULL, " \n", &save));) {
                j->funcs = xalloc(j->funcs, (j->nfunc + 1) * sizeof *j->funcs);
                j->funcs[j->nfunc++] = strdup(fn);
            }
            j->src = xalloc(NULL, j->len);
            if (fread(j->src, 1, j->len, stdin) != j->len) break;
            if (!started)
                for (; started < threads; started++) pthread_create(&t[started], NULL, worker, (void *)(intptr_t)started);
            pthread_mutex_lock(&qlock);
            while (queued >= maxqueue) pthread_cond_wait(&qspace, &qlock);
            if (tail) tail->next = j;
            else head = j;
            tail = j;
            queued++;
            pthread_cond_signal(&qready);
            pthread_mutex_unlock(&qlock);
        }
    }
    pthread_mutex_lock(&qlock);
    done = 1;
    pthread_cond_broadcast(&qready);
    pthread_mutex_unlock(&qlock);
    for (int i = 0; i < started; i++) pthread_join(t[i], NULL);
    return 0;
}
