/* score 25 (was 130): everything matches but the register the loop's sign-extension
   pseudo lives in.  What is established:

   - A do-while with an explicit source-level guard.  The guard reads the first
     word SIGNED (lh) and compares it, while the loop bottom reads it UNSIGNED
     (lhu) and keeps a zero-extended copy for the 0x8000 flag test: two
     different reads, so the compiler cannot be a plain rotated while loop
     (see ChunkFindStrip in field, whose guard and bottom are identical lh).
   - word = head must be a plain copy: word s32 (u16 masks with andi 0xffff,
     s16 folds the bottom's unsigned read back into an lh).
   - The (s16) casts expand as sll/sra, which combine cannot fold back into a
     signed load; any s16 VARIABLE assigned from word (head = word, with or
     without the cast) expands as a sign_extend insn that combine DOES refold
     into an extra lh.  So the compare value must stay a bare cast.
   - type = 0xFF; type = ((s16)(word = ...)) & type;  The variable mask stops
     the tree from folding (s16)x & 0xFF into x & 0xFF, so the andi reads the
     sign-extended value (disc: andi v1,v1).  CSE turns the mask back into the
     255 immediate.  The assignment inside the cast gives the load a fresh
     temp: lhu v0; daddu a1,v0 (the disc's detour copy).
   - new_var (always 0) and the empty do{}while(new_var) only shift the
     register allocation; without them p leaves a0 (score 465).

   Remaining 25 = the sign-extension pseudo wants v1 (sharing type's register,
   as the guard does) but gcc homes it in v0 (sharing the load temp's).  Four
   wrong-operand rows: sll/sra dest, bne src, andi src.  levers (3367),
   permute (646k iterations) and variants (16 combinations of new_var type,
     empty-loop spelling, mask spelling) all bottom out at 25.

   Findings from the 2026-12-29 second pass (all still 25 or worse, but they
   narrow where the answer is):

   - The disc's bottom chain (lhu v0; daddu a1,v0; sll v1,a1; sra v1,v1;
     bne v1,a2; andi v1,v1 in the delay slot) has the sll-TEMP, the cast and
     type all sharing v1; ours shares v0 between the load temp and the cast.
     The cast qty is bottom-block-local in this source shape, so local-alloc's
     first-free scan hands it v0.
   - `word = *(u16*)p; NO_TAIL_CALL(); head = (s16)word;` (mask at the bottom,
     type separate) reproduces the detour copy AND blocks the refold: head
     lands in v1 with sra writing it.  But that family shifts every other
     register up by one (p->a1, word->a2, const->a3, type->a0) because head's
     pseudo is then also live in the guard block and conflicts there.
   - Mask-at-top structure (head the ONLY loop variable, `head &= 0xFF` as the
     first statement of the body, `head = (s16)(word = *(u16*)p)` at the
     bottom) is CONFIRMED to produce the disc's two andi v1,v1 (gcc duplicates
     the loop-head mask into the back-edge delay slot and retargets the bne to
     the slti) and puts head in v1 - score 130 with a memory-clobber barrier
     `__asm__("" : : : "memory")` between the load and the cast.  Plain
     NO_TAIL_CALL does NOT stop that refold in this shape (the "extra lh" is
     CSE chasing through the copy to the load, not combine); the memory
     clobber does - but it also drops the detour copy (lhu goes straight into
     word's home) and the sll temp still lands in v0.
   - The detour copy (lhu into a temp + daddu into word) only appears with the
     assignment-as-expression spelling, which cannot take a barrier between
     the load and the cast; the barrier needs separate statements, which load
     straight into word.  These two requirements still have no common
     spelling.
   - A NO_TAIL_CALL between `type = head;` and `type &= 0xFF;` at the guard
     (to keep that move alive so type coalesces with head into v1) compiles to
     the same 25. */
#include "common.h"
#include "ninja.h"

s32 thCnkPlistHasStripFlag80(NJS_CNK_MODEL *model) {
    s16 *p;
    s16 head;
    s32 word;
    s32 type;
    short new_var;

    new_var = 0;
    p = model->plist;
    if (p != 0) {
        head = *p;
        if (head != NJD_ENDOFF) {
            word = head;
            type = head;
            type &= 0xFF;
            do {
                if (type < NJD_TINYOFF) {
                    p += 1;
                } else {
                    if (type < NJD_MATOFF) {
                        p += 2;
                    } else {
                        p += 1;
                        if (type >= NJD_STRIPOFF && (word & 0x8000)) {
                            return 1;
                        }
                        p = (p + *p) + 1;
                    }
                    do {
                    } while (new_var);
                }
                type = 0xFF;
                type = ((s16)(word = *(u16 *)p)) & type;
            } while ((s16)word != NJD_ENDOFF);
        }
    }
    return new_var;
}
