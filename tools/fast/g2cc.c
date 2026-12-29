/*
 * g2cc: compile one C file the way the game was built.
 *
 *   g2cc [-b binary] [-s skew] [-n] in.c out.o [flag...]
 *
 * The compiler is Sony's ee-gcc 2.9-ee-991111-01; its assembly gets the fix-ups
 * of g2fix.h and goes through the assembler shipped with ee-gcc 2.96, which
 * reproduces the original delay slots and float instructions (the current GNU
 * assembler does not). A file that needs a different small-data limit says so
 * on a line of its own: a comment "G: 8". Some original files (the sound
 * requests of BATTLE.BIN among them) were built without the first scheduling
 * pass, which shows as struct stores staying in source order ahead of the
 * call's address load: `#pragma nosched` does that (a pragma, not a comment,
 * so that it survives the preprocessor in the permuter and the levers).
 * Some library files were assembled with the 1999 assembler, which leaves delay
 * slots empty where the later one moves `dli`'s second half or an `mflo` into
 * them: `#pragma oldas`. A file can ask for the earlier build, 2.9-ee-991111, with
 * `#pragma cc 991111`; nothing on the disc needs it. Some of libm was compiled
 * with `-fno-builtin` (fabsf is then a call), `#pragma nobuiltin`.
 * The battle modules were built without optimisation (frame pointers, every
 * variable in memory), but for a few functions that say `#pragma O2`;
 * `#pragma O0` says the same elsewhere.
 * Hand-written library code is only 4-aligned: a function followed, inside
 * what would be its padding, by the next one goes in a file marked with a
 * comment "unpadded text": its .text ends with its last function. A file that
 * starts on such an address (the config says where) is only 4-aligned.
 * A file whose jump table is the last thing in its program says "unpadded
 * rodata": its .rodata ends with the table.
 *
 * A string literal the file owns is written STR_XXXXXXXX (its address on the
 * disc), so that no game text is in the source: the definition is read from
 * the disc here. Where config/<binary>.yaml places the file's .rodata decides
 * how its jump tables are aligned.
 *
 *   -b  the program the file belongs to (default: its directory's name)
 *   -s  where, modulo 16, its .rodata starts (default: what the config says)
 *   -n  leave the object as ee-as wrote it (no objcopy)
 *   flag...  more compiler flags
 *
 * Build: make does it for tools/compile.py and the objects of `make check`.
 */
#define _GNU_SOURCE
#include <ctype.h>
#include <elf.h>
#include <spawn.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "g2fix.h"

extern char **environ;

static char root[4096];

static void die(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    fputs("g2cc: ", stderr);
    vfprintf(stderr, fmt, args);
    fputc('\n', stderr);
    va_end(args);
    exit(1);
}

static char *format(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    char *out;
    if (vasprintf(&out, fmt, args) < 0) die("out of memory");
    va_end(args);
    return out;
}

/* NULL if it can't be opened; NUL-terminated */
static char *slurp(const char *path, size_t *len) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    size_t cap = 1 << 16, n = 0, got;
    char *data = xalloc(NULL, cap);
    while ((got = fread(data + n, 1, cap - n - 1, f)) > 0)
        if ((n += got) + 1 == cap) data = xalloc(data, cap *= 2);
    fclose(f);
    data[n] = 0;
    if (len) *len = n;
    return data;
}

static void spit(const char *path, const char *data, size_t len) {
    FILE *f = fopen(path, "wb");
    if (!f || fwrite(data, 1, len, f) != len || fclose(f)) die("cannot write %s", path);
}

/* The part after `prefix` of the first line that starts with it, or NULL. */
static const char *line_after(const char *code, const char *prefix) {
    size_t n = strlen(prefix);
    for (const char *line = code; line; line = strchr(line, '\n'), line = line ? line + 1 : NULL)
        if (!strncmp(line, prefix, n)) return line + n;
    return NULL;
}

static int ends_line(const char *s) { return !*s || *s == '\n' || (*s == '\r' && s[1] == '\n'); }

static int small_data(const char *code) {
    for (const char *at = code; (at = line_after(at, "/* G: "));) {
        char *end;
        long n = strtol(at, &end, 10);
        if (isdigit((unsigned char)*at) && !strncmp(end, " */", 3) && ends_line(end + 3)) return n;
    }
    return 0;
}

/* whether a line of `code` is `#pragma <name>` */
static int pragma(const char *code, const char *name) {
    char *prefix = format("#pragma %s", name);
    for (const char *at = code; (at = line_after(at, prefix));)
        if (ends_line(at)) return 1;
    return 0;
}

static int optimisation(const char *code, const char *binary) {
    for (const char *at = code; (at = line_after(at, "#pragma O"));)
        if (*at >= '0' && *at <= '2' && ends_line(at + 1)) return *at - '0';
    return strcmp(binary, "modules") ? 2 : 0;
}

/* ---- strings ------------------------------------------------------------- */

/* as tools/binaries.py */
static const struct { const char *name, *path; uint32_t vram; } binaries[] = {
    {"main", "main.rom", 0x250000},         {"field", "BIN/FIELD.BIN", 0x178000},
    {"battle", "BIN/BATTLE.BIN", 0x108000}, {"title", "BIN/GR2TITLE.BIN", 0x178000},
    {"movie", "BIN/GR2MOVIE.BIN", 0x108000}, {"ending", "BIN/ENDING.BIN", 0x178000},
    {"copylogo", "BIN/COPYLOGO.BIN", 0x108000},
    {"modules", "../build/modules/modules.rom", 0x01000000},
};

static int is_word(int c) { return isalnum(c) || c == '_'; }

static int by_address(const void *a, const void *b) { return strcmp(a, b); }

/* Write to `header` the #defines giving each STR_XXXXXXXX of `code` the text at
 * that address. Returns 0, writing nothing, if the code names none. */
static int strings(const char *code, const char *binary, const char *header) {
    char (*used)[9] = NULL;
    size_t n = 0;
    for (const char *at = code; (at = strstr(at, "STR_")); at += 4) {
        size_t k = 0;
        while (k < 8 && at[4 + k] && strchr("0123456789ABCDEF", at[4 + k])) k++;
        if (k < 8 || is_word((unsigned char)at[12]) || (at > code && is_word((unsigned char)at[-1]))) continue;
        used = xalloc(used, (n + 1) * sizeof *used);
        memcpy(used[n], at + 4, 8);
        used[n++][8] = 0;
    }
    if (!n) return 0;
    qsort(used, n, sizeof *used, by_address);
    size_t b = 0, count = sizeof binaries / sizeof *binaries;
    while (b < count && strcmp(binaries[b].name, binary)) b++;
    if (b == count) die("%s: not one of the programs", binary);
    char *path = format("%s/disc/%s", root, binaries[b].path);
    size_t size;
    char *image = slurp(path, &size);
    if (!image) die("cannot read %s", path);
    FILE *f = fopen(header, "w");
    if (!f) die("cannot write %s", header);
    for (size_t i = 0; i < n; i++) {
        if (i && !strcmp(used[i], used[i - 1])) continue;
        long long at = (long long)strtoul(used[i], NULL, 16) - binaries[b].vram;
        const char *end = at >= 0 && (size_t)at < size ? memchr(image + at, 0, size - at) : NULL;
        if (!end) die("STR_%s: not a string in %s", used[i], binary);
        fprintf(f, "#define STR_%s \"", used[i]);
        for (const char *c = image + at; c < end; c++) fprintf(f, "\\%03o", (unsigned char)*c);
        fputs("\"\n", f);
    }
    if (fclose(f)) die("cannot write %s", header);
    free(image);
    free(used);
    return 1;
}

/* ---- where the .rodata goes ---------------------------------------------- */

/* The offset in the program of the `kind` piece named after the file
 * `source`, <root>/src/<directory>/<stem>.c, in config/<directory>.yaml; -1 if
 * it has none. */
static long config_offset(const char *source, const char *kind) {
    char *prefix = format("%s/src/", root);
    if (strncmp(source, prefix, strlen(prefix))) return -1;
    const char *directory = source + strlen(prefix), *slash = strchr(directory, '/');
    if (!slash || strchr(slash + 1, '/')) return -1;
    const char *dot = strrchr(slash + 1, '.');
    int stem = dot ? (int)(dot - slash - 1) : (int)strlen(slash + 1);
    char *config = slurp(format("%s/config/%.*s.yaml", root, (int)(slash - directory), directory), NULL);
    if (!config) return -1;
    char *wanted = format(", %s, %.*s]", kind, stem, slash + 1);
    for (const char *at = config; (at = strstr(at, wanted)); at++) {
        const char *digits = at;
        while (digits > config && strchr("0123456789ABCDEF", digits[-1])) digits--;
        if (digits < at && digits - config >= 3 && !strncmp(digits - 3, "[0x", 3)) return strtol(digits, NULL, 16);
    }
    return -1;
}

/* For a module function, tools/modules.py lists where its jump tables are; for
 * the rest the config says where the file's .rodata is. */
static int rodata_skew(const char *source) {
    char *prefix = format("%s/src/modules/", root);
    if (!strncmp(source, prefix, strlen(prefix))) {
        const char *name = source + strlen(prefix), *dot = strrchr(name, '.');
        char *skews = slurp(format("%s/build/modules/skew.txt", root), NULL);
        if (!skews) return 0;
        const char *at = line_after(skews, format("%.*s ", dot ? (int)(dot - name) : (int)strlen(name), name));
        return at ? atoi(at) : 0;
    }
    long at = config_offset(source, ".rodata");
    return at < 0 ? 0 : at % 16;
}

/* ---- the compiler and the assembler -------------------------------------- */

static void run(char *const argv[]) {
    pid_t pid;
    int status;
    if (posix_spawnp(&pid, argv[0], NULL, NULL, argv, environ)) die("cannot run %s", argv[0]);
    if (waitpid(pid, &status, 0) < 0 || !WIFEXITED(status) || WEXITSTATUS(status)) exit(1);
}

static void make_directories(const char *path) {
    char *copy = strdup(path);
    for (char *slash = copy + 1; (slash = strchr(slash, '/')); slash++) {
        *slash = 0;
        mkdir(copy, 0777);
        *slash = '/';
    }
    free(copy);
}

/* `path` with `suffix` in place of its last one */
static char *with_suffix(const char *path, const char *suffix) {
    const char *name = strrchr(path, '/'), *dot = strrchr(path, '.');
    name = name ? name + 1 : path;
    int n = dot && dot > name ? (int)(dot - path) : (int)strlen(path);
    return format("%.*s%s", n, path, suffix);
}

/* Cut the padding after the last function off the object's .text. */
static void unpad_text(const char *path) {
    size_t len;
    char *data = slurp(path, &len);
    if (!data) die("cannot read %s", path);
    Elf32_Ehdr *ehdr = (Elf32_Ehdr *)data;
    Elf32_Shdr *sections = (Elf32_Shdr *)(data + ehdr->e_shoff);
    const char *names = data + sections[ehdr->e_shstrndx].sh_offset;
    int text = 0;
    for (int i = 1; i < ehdr->e_shnum; i++)
        if (!strcmp(names + sections[i].sh_name, ".text")) text = i;
    Elf32_Word end = 0;
    for (int i = 1; i < ehdr->e_shnum; i++) {
        if (sections[i].sh_type != SHT_SYMTAB) continue;
        const Elf32_Sym *symbols = (const Elf32_Sym *)(data + sections[i].sh_offset);
        for (size_t s = 0; s < sections[i].sh_size / sizeof *symbols; s++)
            if (symbols[s].st_shndx == text && ELF32_ST_TYPE(symbols[s].st_info) == STT_FUNC &&
                symbols[s].st_value + symbols[s].st_size > end)
                end = symbols[s].st_value + symbols[s].st_size;
    }
    if (!text || !end || end > sections[text].sh_size) die("%s: no function to end .text at", path);
    sections[text].sh_size = end;
    spit(path, data, len);
    free(data);
}

/* Cut the padding after the last jump table off the object's .rodata, for a
 * file whose table ends the program on the disc. */
static void unpad_rodata(const char *path) {
    size_t len;
    char *data = slurp(path, &len);
    if (!data) die("cannot read %s", path);
    Elf32_Ehdr *ehdr = (Elf32_Ehdr *)data;
    Elf32_Shdr *sections = (Elf32_Shdr *)(data + ehdr->e_shoff);
    const char *names = data + sections[ehdr->e_shstrndx].sh_offset;
    int rodata = 0;
    Elf32_Word end = 0;
    for (int i = 1; i < ehdr->e_shnum; i++)
        if (!strcmp(names + sections[i].sh_name, ".rodata")) rodata = i;
    for (int i = 1; i < ehdr->e_shnum; i++) {
        if (sections[i].sh_type != SHT_REL || (int)sections[i].sh_info != rodata) continue;
        const Elf32_Rel *rel = (const Elf32_Rel *)(data + sections[i].sh_offset);
        for (size_t r = 0; r < sections[i].sh_size / sizeof *rel; r++)
            if (rel[r].r_offset + 4 > end) end = rel[r].r_offset + 4;
    }
    if (!rodata || !end || end > sections[rodata].sh_size) die("%s: no table to end .rodata at", path);
    sections[rodata].sh_size = end;
    spit(path, data, len);
    free(data);
}

int main(int argc, char **argv) {
    const char *binary = NULL;
    int skew = -1, objcopy = 1, opt;
    while ((opt = getopt(argc, argv, "+b:s:n")) != -1) {
        if (opt == 'b') binary = optarg;
        else if (opt == 's') skew = atoi(optarg);
        else if (opt == 'n') objcopy = 0;
        else return 2;
    }
    if (argc - optind < 2) {
        fputs("usage: g2cc [-b binary] [-s skew] [-n] in.c out.o [flag...]\n", stderr);
        return 2;
    }
    const char *in = argv[optind], *out = argv[optind + 1];
    char **flags = argv + optind + 2;
    int nflags = argc - optind - 2;

    /* this is <root>/build/tools/<libc>/g2cc */
    ssize_t got = readlink("/proc/self/exe", root, sizeof root - 1);
    if (got < 0) die("cannot find myself");
    root[got] = 0;
    for (int i = 0; i < 4; i++) {
        char *slash = strrchr(root, '/');
        if (!slash) die("not where make puts me");
        *slash = 0;
    }

    char *source = realpath(in, NULL);
    char *code = source ? slurp(source, NULL) : NULL;
    if (!code) die("cannot read %s", in);
    if (!binary) {
        char *parent = strdup(source);
        *strrchr(parent, '/') = 0;
        char *slash = strrchr(parent, '/');
        binary = slash ? slash + 1 : parent;
    }
    char *g = format("-G%d", small_data(code));
    int level = optimisation(code, binary);
    char *asmpath = with_suffix(out, ".s"), *header = with_suffix(out, ".str.h");
    make_directories(asmpath);
    int has_strings = strings(code, binary, header);

    int later = !pragma(code, "cc 991111");
    char *cc[17 + nflags];
    int n = 0;
    cc[n++] = format("%s/tools/compilers/ee-gcc2.9-991111%s/bin/ee-gcc", root, later ? "-01" : "");
    cc[n++] = format("-O%d", level);
    for (int i = 0; i < nflags; i++) cc[n++] = flags[i];
    if (pragma(code, "nosched")) cc[n++] = "-fno-schedule-insns";
    if (pragma(code, "nobuiltin")) cc[n++] = "-fno-builtin";
    cc[n++] = g;
    cc[n++] = "-Wall";
    cc[n++] = "-I";
    cc[n++] = format("%s/include", root);
    if (has_strings) {
        cc[n++] = "-include";
        cc[n++] = header;
    }
    cc[n++] = "-S";
    cc[n++] = source;
    cc[n++] = "-o";
    cc[n++] = asmpath;
    cc[n] = NULL;
    run(cc);

    size_t len;
    char *text = slurp(asmpath, &len);
    if (!text) die("no assembly in %s", asmpath);
    text = fixups(text, &len, volatile_slots_marked(code), later);
    spit(asmpath, text, len);
    if (skew < 0) skew = rodata_skew(source);
    if (skew) align_tables(asmpath, text, len, skew);

    /* built without optimisation, the original was assembled for debugging,
     * which leaves delay slots empty */
    const char *assembler = pragma(code, "oldas") ? "ee-gcc2.9-991111-01/ee/bin/as" : "ee-gcc2.96/bin/ee-as";
    char *as[] = {format("%s/tools/compilers/%s", root, assembler), "-EL", "-mcpu=r5900", "-mabi=eabi", g,
                  asmpath, "-o", (char *)out, level ? NULL : "-g", NULL};
    run(as);
    if (!objcopy) return 0;
    /* ee-as writes a symbol table modern ld rejects; objcopy rewrites it.
     * Functions are only 8-aligned, so a file can start on such an address,
     * and so can its .rodata. */
    /* the config says where a file starts; one it doesn't list (a copy, say) may
     * be named by an address, which then ends in 4 or C on such a boundary */
    long start = config_offset(source, "c");
    const char *name = strrchr(source, '/') + 1, *dot = strrchr(name, '.');
    int odd = start >= 0 ? start % 8 == 4 : dot && dot > name && (dot[-1] == '4' || dot[-1] == 'C');
    char *copy[] = {"mips-linux-gnu-objcopy", "--set-section-alignment", odd ? ".text=4" : ".text=8",
                    "--set-section-alignment", ".rodata=8", (char *)out, NULL};
    run(copy);
    if (marked(code, "/* unpadded text */")) unpad_text(out);
    if (marked(code, "/* unpadded rodata */")) unpad_rodata(out);
    return 0;
}
