/* What is done to the compiler's assembly before ee-as sees it, shared by the
 * build (g2cc.c) and the scoring engine (g2score.c). Include after
 * <stdio.h>, <stdlib.h>, <string.h> and <stdint.h>, with _GNU_SOURCE. */

static void *xalloc(void *p, size_t n) {
    p = realloc(p, n ? n : 1);
    if (!p) { fputs("out of memory\n", stderr); exit(1); }
    return p;
}

/* gcc leaves the nop a float compare needs to its assembler, which ee-as does
 * not add in front of a branch whose delay slot gcc has filled. Frees `text`;
 * returns the new text and its length. */
static char *hazard_nops(char *text, size_t *len) {
    /* the text never grows: "\t#nop\n" becomes "\tnop\n" */
    char *out = xalloc(NULL, *len + 1), *at = out;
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
        line = end;
    }
    *at = 0;
    *len = at - out;
    free(text);
    return out;
}

/* The original assembler leaves a branch after a double loaded from memory
 * (li.d of a value with low bits set) with an empty delay slot; this one moves
 * the load into it. Returns the new text. */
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

/* Sony's libraries were assembled by an assembler that did move volatile loads
 * and stores into delay slots: a file of theirs says so on a line of its own. */
__attribute__((unused))
static int volatile_slots_marked(const char *code) {
    static const char mark[] = "/* volatile in delay slots */";
    for (const char *line = code; line; line = strchr(line, '\n'), line = line ? line + 1 : NULL)
        if (!strncmp(line, mark, sizeof mark - 1) &&
            (!line[sizeof mark - 1] || line[sizeof mark - 1] == '\n' || line[sizeof mark - 1] == '\r'))
            return 1;
    return 0;
}

/* What the original assembler never had in a branch delay slot (where gcc and
 * this assembler would put it), and the two nops in front of every float divide
 * and square root: every one on the disc (all seven files) has them, even two
 * divides in a row, a workaround for the R5900's divide unit. A float
 * instruction gcc itself put in a slot goes back in front of its branch (a
 * branch-likely annuls its slot, so those are left alone). Returns the new
 * text. */
static char *slot_rules(char *text, size_t *len, int volatile_slots) {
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
                if (is_divide(slot + 1)) fputs("\tnop\n\tnop\n", f);
                fwrite(slot + 1, 1, after - slot, f);
                fwrite(line, 1, slot + 1 - line, f);
                fputs("\tnop\n", f);
                line = after + 1;
                stays = ei = 0;
                continue;
            }
        }
        if (is_divide(line)) fputs("\tnop\n\tnop\n", f);
        if (stays && is_branch(line, 1)) {
            fputs("\t.set\tnoreorder\n", f);
            fwrite(line, 1, next - line, f);
            fputs("\tnop\n\t.set\treorder\n", f);
        } else {
            fwrite(line, 1, next - line, f);
        }
        stays = no_slot(line) || (!volatile_slots && !strncmp(line, unmark, sizeof unmark - 1)) ||
                (ei && !strncmp(line + strspn(line, " \t"), "#NO_APP\n", 8));
        ei = !strncmp(line, "\tei\n", 4);
        line = next;
    }
    fclose(f);
    free(text);
    *len = size;
    return out;
}

/* Everything done to the compiler's assembly before it is assembled, but the
 * jump tables. */
static char *fixups(char *text, size_t *len, int volatile_slots) {
    text = hazard_nops(text, len);
    text = slot_rules(text, len, volatile_slots);
    return double_then_branch(text, len);
}

/* Jump tables are 16-aligned in the original files; in a piece of .rodata that
 * starts `skew` bytes past such a boundary they pad differently. Writes the
 * text padded so to `path` and returns 1 if there is a table to pad. */
static int align_tables(const char *path, const char *text, size_t len, int skew) {
    if (!memmem(text, len, "\t.rdata\n", 8)) return 0;
    FILE *f = fopen(path, "wb");
    if (!f) return 0;
    int labelled = 0, padded = 0;
    for (const char *line = text; line < text + len;) {
        const char *end = memchr(line, '\n', text + len - line);
        end = end ? end + 1 : text + len;
        if (!strncmp(line, "\t.align\t4\n", 10))
            fprintf(f, "\t.align\t2\n\t.space\t(0-(%d+.-$Lrodata_start))&15\n", skew), padded = 1;
        else
            fwrite(line, 1, end - line, f);
        if (!labelled && !strncmp(line, "\t.rdata\n", 8)) fputs("$Lrodata_start:\n", f), labelled = 1;
        line = end;
    }
    fclose(f);
    return padded;
}
