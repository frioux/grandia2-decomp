/*
 * g2score: compile candidate C and score it against the disc's code, as fast
 * as the two compiler processes allow. Python generates candidates; everything
 * that happens per candidate happens here.
 *
 *   g2score -j N -I includedir -w workdir -c cc1 -a ee-as
 *
 * stdin:
 *   S <name> <hexaddr>                        a symbol the linker would know
 *   T <func> <hexaddr> <n> <hexword>...       a function's original code
 *   J <id> <G> <len> <func>...\n<len bytes>   compile a source, score functions
 * stdout, one line per job and function, in completion order:
 *   R <id> <func> <score> \t <notes> \t <hexword>...   (our linked code)
 *
 * The score is 0 when the linked bytes are identical (see core.py).
 * Sources whose cc1 output was seen before skip the assembler.
 *
 * Build: make fast   (core.py also does it whenever this file changes)
 */
#define _GNU_SOURCE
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

static const char *cc1, *as, *incdir, *workdir;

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

static int score_words(const uint32_t *a, int n, const uint32_t *b, int m) {
    while (n && !a[n - 1]) n--;
    while (m && !b[m - 1]) m--;
    int pre = 0;
    while (pre < n && pre < m && a[pre] == b[pre]) pre++;
    a += pre; b += pre; n -= pre; m -= pre;
    while (n && m && a[n - 1] == b[m - 1]) n--, m--;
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
    static const char *const data[] = {".data", ".rodata", ".sdata", ".lit4", ".lit8", ".sbss", ".bss"};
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

static void compare(const unsigned char *o, size_t size, struct result *r) {
    struct target *t = find_target(r->func);
    r->score = FAILED;
    if (!t) { append(&r->notes, "%s", "no original code known"); return; }
    if (size < sizeof(Elf32_Ehdr)) { append(&r->notes, "%s", "bad object"); return; }
    const Elf32_Ehdr *eh = (const void *)o;
    const Elf32_Shdr *sh = (const void *)(o + eh->e_shoff);
    const char *shstr = (const char *)o + sh[eh->e_shstrndx].sh_offset;
    const unsigned char *text = NULL;
    const Elf32_Sym *symtab = NULL;
    const char *strtab = NULL;
    const Elf32_Rel *rel = NULL;
    size_t textsize = 0, nsym = 0, nrel = 0;
    char *own = NULL;
    for (int i = 0; i < eh->e_shnum; i++) {
        const char *name = shstr + sh[i].sh_name;
        if (!strcmp(name, ".text")) text = o + sh[i].sh_offset, textsize = sh[i].sh_size;
        else if (is_data(name) && sh[i].sh_size) append(&own, " %s", name);
        if (sh[i].sh_type == SHT_SYMTAB) {
            symtab = (const void *)(o + sh[i].sh_offset);
            nsym = sh[i].sh_size / sizeof *symtab;
            strtab = (const char *)o + sh[sh[i].sh_link].sh_offset;
        }
        if (!strcmp(name, ".rel.text")) rel = (const void *)(o + sh[i].sh_offset), nrel = sh[i].sh_size / sizeof *rel;
    }
    const Elf32_Sym *fn = NULL;
    for (size_t i = 0; i < nsym; i++)
        if (ELF32_ST_TYPE(symtab[i].st_info) == STT_FUNC && symtab[i].st_shndx && symtab[i].st_size &&
            !strcmp(strtab + symtab[i].st_name, r->func))
            fn = &symtab[i];
    if (!fn || !text || fn->st_value + fn->st_size > textsize) {
        append(&r->notes, "%s", "not defined by the source");
        free(own);
        return;
    }
    uint32_t at = fn->st_value, address = t->addr;
    int n = fn->st_size / 4;
    uint32_t *words = xalloc(NULL, n * 4), *mask = xalloc(NULL, n * 4);
    memcpy(words, text + at, n * 4);
    memset(mask, 0xFF, n * 4);
    int unknown = 0;
    for (size_t i = 0; i < nrel; i++) {
        uint32_t offset = rel[i].r_offset, type = ELF32_R_TYPE(rel[i].r_info), index = ELF32_R_SYM(rel[i].r_info);
        if (offset < at || offset >= at + 4u * n) continue;
        const Elf32_Sym *s = &symtab[index];
        const char *symbol = ELF32_ST_TYPE(s->st_info) == STT_SECTION ? shstr + sh[s->st_shndx].sh_name
                                                                      : strtab + s->st_name;
        uint32_t k = (offset - at) / 4, value = 0, field = words[k] & 0xFFFF;
        int known = 1;
        int32_t addend = 0;
        if (!strcmp(symbol, ".text")) value = address - at;
        else known = resolve(symbol, &value);
        if (type == R_MIPS_HI16) {
            int paired = 0;
            for (size_t j = i + 1; j < nrel; j++)
                if (ELF32_R_TYPE(rel[j].r_info) == R_MIPS_LO16 && ELF32_R_SYM(rel[j].r_info) == index) {
                    addend = (field << 16) + (int16_t)(le32(text + rel[j].r_offset) & 0xFFFF);
                    paired = 1;
                    break;
                }
            known = known && paired;
        }
        if (type != R_MIPS_26 && type != R_MIPS_HI16 && type != R_MIPS_LO16 && type != R_MIPS_GPREL16) known = 0;
        if (!known) {
            mask[k] = type == R_MIPS_26 ? 0xFC000000 : 0xFFFF0000;
            if (!unknown++) append(&r->notes, "unknown address for %s; ", symbol);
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
    r->score = score_words(words, n, theirs, t->n);
    if (own) append(&r->notes, "has data of its own (%s), which is not compared", own + 1);
    if (r->notes && !r->score) r->score = 1;
    r->words = words;
    r->n = n;
    free(mask); free(theirs); free(own);
}

/* ---- jobs ---------------------------------------------------------------- */

struct job { long id; int g, nfunc; char **funcs; char *src; size_t len; struct job *next; };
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
    argv[n++] = (char *)cc1;
    argv[n++] = c;
    argv[n++] = g;
    for (size_t i = 0; i < NDEF; i++) argv[n++] = (char *)defines[i];
    argv[n++] = "-I";
    argv[n++] = (char *)incdir;
    argv[n++] = "-O2";
    argv[n++] = "-o";
    argv[n++] = s;
    argv[n] = NULL;
    if (run(cc1, argv, e)) {
        char *message = read_file(e, NULL);
        fail(j, message);
        free(message);
        return;
    }

    size_t len = 0;
    char *asmtext = read_file(s, &len);
    if (!asmtext) { fail(j, "no assembly"); return; }
    uint64_t key = fnv(g, strlen(g), 14695981039346656037ULL);
    for (int i = 0; i < j->nfunc; i++) key = fnv(j->funcs[i], strlen(j->funcs[i]) + 1, key);
    for (char *line = asmtext; line < asmtext + len;) {
        char *end = memchr(line, '\n', asmtext + len - line);
        end = end ? end + 1 : asmtext + len;
        if (strncmp(line, "\t.file", 6)) key = fnv(line, end - line, key);
        line = end;
    }
    free(asmtext);

    pthread_mutex_lock(&clock_);
    struct seen *hit = cache[key % HSIZE];
    while (hit && hit->key != key) hit = hit->next;
    pthread_mutex_unlock(&clock_);
    if (hit) {
        for (int i = 0; i < hit->nfunc; i++) emit(j->id, &hit->results[i]);
        return;
    }

    char *aargv[] = {(char *)as, "-EL", "-mcpu=r5900", "-mabi=eabi", g, s, "-o", o, NULL};
    unlink(o);
    if (run(as, aargv, e)) {
        char *message = read_file(e, NULL);
        fail(j, message);
        free(message);
        return;
    }
    size_t osize = 0;
    unsigned char *obj = (unsigned char *)read_file(o, &osize);
    if (!obj) { fail(j, "no object"); return; }
    struct result *results = xalloc(NULL, j->nfunc * sizeof *results);
    for (int i = 0; i < j->nfunc; i++) {
        results[i] = (struct result){strdup(j->funcs[i]), FAILED, NULL, 0, NULL};
        compare(obj, osize, &results[i]);
        emit(j->id, &results[i]);
    }
    free(obj);
    pthread_mutex_lock(&clock_);
    if (cached < 200000) {
        struct seen *x = xalloc(NULL, sizeof *x);
        *x = (struct seen){key, j->nfunc, results, cache[key % HSIZE]};
        cache[key % HSIZE] = x;
        cached++;
    }
    pthread_mutex_unlock(&clock_);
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
    while ((opt = getopt(argc, argv, "j:I:w:c:a:")) != -1) {
        if (opt == 'j') threads = atoi(optarg);
        else if (opt == 'I') incdir = optarg;
        else if (opt == 'w') workdir = optarg;
        else if (opt == 'c') cc1 = optarg;
        else if (opt == 'a') as = optarg;
    }
    if (!incdir || !workdir || !cc1 || !as || threads < 1) {
        fputs("usage: g2score -j N -I include -w workdir -c cc1 -a ee-as\n", stderr);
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
