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
     empty-loop spelling, mask spelling) all bottom out at 25.  Next ideas:
     put a block boundary or a conflicting pseudo in v0 over the bottom block
     (gcc shares v0 between the load temp and the cast here, the disc does
     not); or make the cast's qty conflict with the load temp. */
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
