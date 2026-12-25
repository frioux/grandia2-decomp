/* permuter best, score 265 (it may carry permuter constructs). Earlier note:
 score 170: register choice for the next write position 
*/
#include "common.h"

typedef int u128;
typedef union  {
    u128 q;
    u32 w[4];
} Qword;
extern u32 *D_00820BA8;
extern u32 *D_00820B80;
extern void func_00260428(void);

void func_00260738(void) {
    int new_var;
    int new_var2;
    u32 *start;
    u32 *p;
    func_00260428();
    start = D_00820B80;
    p = D_00820BA8;
    ((Qword *) start)->w[0] = ((((s32) (((u8 *) p) - ((u8 *) start))) >> 4) - 1) | 0x10000000;
    start = p;
    D_00820B80 = start;
    ((Qword *) start)->q = 0;
    new_var = (p = 4);
    new_var2 = 0x10000000;
    ((Qword *) p)->w[0] = new_var2;
    D_00820BA8 = p;
}
