/* What is done to the compiler's assembly before ee-as sees it, shared by the
 * build (g2cc.c) and the scoring engine (g2score.c). Include after
 * <ctype.h>, <stdio.h>, <stdlib.h>, <string.h> and <stdint.h>, with _GNU_SOURCE. */

static void *xalloc(void *p, size_t n) {
    p = realloc(p, n ? n : 1);
    if (!p) { fputs("out of memory\n", stderr); exit(1); }
    return p;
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

/* Whether `line`, which follows `before`, stores the float register that `before`
 * converted to an integer: the pair is one to the original assembler, which
 * never puts the store into a slot. */
static int stores_converted(const char *before, const char *line) {
    if (strncmp(before, "\tcvt.w.s ", 9) && strncmp(before, "\tcvt.w.s\t", 9) && strncmp(before, "\ttrunc.w.s\t", 11)) return 0;
    const char *reg = strchr(before, '$');
    const char *comma = reg ? strchr(reg, ',') : NULL;
    if (!comma || (strncmp(line, "\ts.s\t", 5) && strncmp(line, "\tswc1\t", 6))) return 0;
    return !strncmp(strchr(line, '$') ? strchr(line, '$') : line, reg, comma + 1 - reg);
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

/* Whether two instructions, plain ones on registers, can change places: neither
 * writes a register that the other names. A store or a comparison is not plain. */
static int independent(const char *a, const char *b) {
    static const char *const plain[] = {"add.s", "sub.s", "mul.s", "mov.s", "neg.s", "abs.s", "addu", "subu", "and", "or", "xor", "move", "sll", "srl", "sra"};
    size_t n = a[0] == '\t' ? strcspn(a + 1, "\t\n") : 0;
    int found = 0;
    for (size_t i = 0; i < sizeof plain / sizeof *plain; i++) found |= strlen(plain[i]) == n && !strncmp(a + 1, plain[i], n);
    if (!found) return 0;
    const char *lines[] = {a, b};
    for (int i = 0; i < 2; i++) {
        const char *reg = strchr(lines[i], '$'), *other = lines[!i], *stop = strchr(other, '\n');
        size_t len = reg ? strcspn(reg, ",\n") : 0;
        if (!len || !stop) return 0;
        for (const char *at = other; (at = memchr(at, '$', stop - at)); at++)
            if (!strncmp(at, reg, len) && strcspn(at, ",)\n") == len) return 0;
    }
    return 1;
}

/* whether a line of `code` is exactly `mark` */
static int marked(const char *code, const char *mark) {
    size_t n = strlen(mark);
    for (const char *line = code; line; line = strchr(line, '\n'), line = line ? line + 1 : NULL)
        if (!strncmp(line, mark, n) && (!line[n] || line[n] == '\n' || line[n] == '\r')) return 1;
    return 0;
}

/* Sony's libraries were assembled by an assembler that did move volatile loads
 * and stores (and ei) into delay slots: a file of theirs says so on a line of its own. */
__attribute__((unused))
static int volatile_slots_marked(const char *code) {
    return marked(code, "/* volatile in delay slots */");
}

/* What the original assembler never had in a branch delay slot (where gcc and
 * this assembler would put it), and the two nops in front of every float divide
 * and square root: every one on the disc (all seven files) has them, even two
 * divides in a row, a workaround for the R5900's divide unit. A float
 * instruction gcc itself put in a slot goes back in front of its branch (a
 * branch-likely annuls its slot, so those are left alone), and the instruction
 * before it (or before another divide, the save of $31 aside) takes the slot of a call if it can. The later compiler
 * (`later`) writes the two nops itself. Returns the new text. */
static char *slot_rules(char *text, size_t *len, int volatile_slots, int later) {
    static const char open[] = "\t.set\tnoreorder\n\t.set\tnomacro\n";
    static const char unmark[] = "\t#.set\tnovolatile\n";
    char *out = NULL;
    size_t size = 0;
    FILE *f = open_memstream(&out, &size);
    if (!f) return text;
    const char *end = text + *len;
    int stays = 0, ei = 0; /* the line before must not move into a slot; was an ei */
    const char *before = "";
    const char *kept = NULL; /* a line that divides and the save of $31 were written behind */
    size_t kept_at = 0;
    for (const char *line = text; line < end;) {
        const char *next = memchr(line, '\n', end - line);
        next = next ? next + 1 : end;
        if (is_divide(line) && !kept && independent(before, line)) {
            kept = before;
            kept_at = ftell(f) - (line - before);
        } else if (strncmp(line, "\tsd\t$31,", 8) && strncmp(line, open, sizeof open - 1)) {
            kept = NULL;
        }
        if (!strncmp(line, open, sizeof open - 1)) {
            const char *branch = line + sizeof open - 1;
            const char *slot = branch < end ? memchr(branch, '\n', end - branch) : NULL;
            const char *after = slot ? memchr(slot + 1, '\n', end - slot - 1) : NULL;
            if (after && is_branch(branch, 0) && no_slot(slot + 1)) {
                int call = !strncmp(branch, "\tjal\t", 5) && branch[5] != '$';
                const char *last = before;
                size_t moved = call && independent(before, slot + 1) ? line - before : 0;
                if (moved) {
                    fseek(f, -(long)moved, SEEK_CUR);
                } else if (call && kept && independent(kept, slot + 1)) {
                    /* the one before is a divide and the save of $31 */
                    moved = strchr(kept, '\n') + 1 - kept;
                    before = kept;
                    fflush(f);
                    memmove(out + kept_at, out + kept_at + moved, size - kept_at - moved);
                    fseek(f, -(long)moved, SEEK_CUR);
                }
                /* gcc took it from in front of the save of $31, which a call's slot cannot have */
                size_t save = call && !strncmp(last, "\tsd\t$31,", 8) ? line - last : 0;
                if (save) fseek(f, -(long)save, SEEK_CUR);
                if (!later && is_divide(slot + 1)) fputs("\tnop\n\tnop\n", f);
                fwrite(slot + 1, 1, after - slot, f);
                fwrite(last, 1, save, f);
                fwrite(line, 1, slot + 1 - line, f);
                moved ? fwrite(before, 1, moved, f) : fputs("\tnop\n", f);
                line = after + 1;
                before = "";
                kept = NULL;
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
        stays = no_slot(line) || stores_converted(before, line) || (!volatile_slots && !strncmp(line, unmark, sizeof unmark - 1)) ||
                (!volatile_slots && ei && !strncmp(line + strspn(line, " \t"), "#NO_APP\n", 8));
        ei = !strncmp(line, "\tei\n", 4);
        before = line;
        line = next;
    }
    fclose(f);
    free(text);
    *len = size;
    return out;
}

/* The instruction that reads what an mtc1 just wrote stays in front of the
 * return. Returns the new text. */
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

/* Takes out the strings of NUMBER_STRINGS (include/common.h), which are there
 * to be counted, not to be stored. Changes `text` in place. */
static char *drop_counted_strings(char *text, size_t *len) {
    static const char align[] = "\t.align\t3\n$LC", string[] = ":\n\t.ascii\t\"@before ";
    if (!strstr(text, string)) return text;
    char *at = text;
    for (const char *line = text, *stop = text + *len; line < stop;) {
        if (!strncmp(line, align, sizeof align - 1)) {
            const char *colon = line + sizeof align - 1;
            while (isdigit((unsigned char)*colon)) colon++;
            if (!strncmp(colon, string, sizeof string - 1)) {
                line = strchr(colon + sizeof string - 1, '\n') + 1;
                continue;
            }
        }
        const char *end = memchr(line, '\n', stop - line);
        end = end ? end + 1 : stop;
        size_t n = end - line;
        memmove(at, line, n);
        at += n;
        line = end;
    }
    *at = 0;
    *len = at - text;
    return text;
}

/* Everything done to the compiler's assembly before it is assembled, but the
 * jump tables. */
static char *fixups(char *text, size_t *len, int volatile_slots, int later) {
    text = drop_counted_strings(text, len);
    text = hazard_nops(text, len);
    text = slot_rules(text, len, volatile_slots, later);
    text = return_after_mtc1(text, len);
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
