#include "common.h"

struct _reent;
void func_0029AF60(void *);
void func_0029AF68(void *);
void func_0029A420(void *, u32);
typedef u32 INTERNAL_SIZE_T;
typedef u32 size_t;
struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;
    INTERNAL_SIZE_T size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};
typedef struct malloc_chunk *mchunkptr;
typedef struct malloc_chunk *mbinptr;
struct _reent;
extern mbinptr D_003FA2A8[128 * 2 + 2];
void *func_0029A678(struct _reent *reent_ptr, size_t bytes) {
    mchunkptr victim;
    INTERNAL_SIZE_T victim_size;
    s32 idx;
    mbinptr bin;
    mchunkptr remainder;
    long remainder_size;
    s32 remainder_index;
    unsigned long block;
    s32 startidx;
    mchunkptr fwd;
    mchunkptr bck;
    mbinptr q;

    INTERNAL_SIZE_T nb = (((long)((bytes) + ((sizeof(INTERNAL_SIZE_T)) + (16 - 1))) <   (long)((sizeof(struct malloc_chunk)) + (16 - 1))) ? (sizeof(struct malloc_chunk)) :    (((bytes) + ((sizeof(INTERNAL_SIZE_T)) + (16 - 1))) & ~((16 - 1))));

    func_0029AF60(reent_ptr);

    if ((nb < 512 - 8)) {
        idx = (((unsigned long)(nb)) >> 3);

        q = ((mbinptr)((char *)&(D_003FA2A8[2 * (idx) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))));
        victim = ((q)->bk);

        if (victim != q) {
            victim_size = ((victim)->size & ~((0x1 | 0x2)));
            {                                                                                bck = victim->bk;                                                                    fwd = victim->fd;                                                                    fwd->bk =  bck;                                                                   bck->fd =  fwd;                                                                };
            (((mchunkptr)(((char *)(victim)) + ( victim_size)))->size |= 0x1);
            func_0029AF68(reent_ptr);
            return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
        }

        idx += 2;
    } else {
        idx = (((((unsigned long)(nb)) >> 9) ==    0) ?       (((unsigned long)(nb)) >>  3):  ((((unsigned long)(nb)) >> 9) <=    4) ?  56 + (((unsigned long)(nb)) >>  6):  ((((unsigned long)(nb)) >> 9) <=   20) ?  91 + (((unsigned long)(nb)) >>  9):  ((((unsigned long)(nb)) >> 9) <=   84) ? 110 + (((unsigned long)(nb)) >> 12):  ((((unsigned long)(nb)) >> 9) <=  340) ? 119 + (((unsigned long)(nb)) >> 15):  ((((unsigned long)(nb)) >> 9) <= 1364) ? 124 + (((unsigned long)(nb)) >> 18):                                           126);
        bin = ((mbinptr)((char *)&(D_003FA2A8[2 * (idx) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))));

        for (victim = ((bin)->bk); victim != bin; victim = victim->bk) {
            victim_size = ((victim)->size & ~((0x1 | 0x2)));
            remainder_size = (sizeof (long) > sizeof (INTERNAL_SIZE_T) && victim_size <  nb    ? -(long) ( nb - victim_size)                               : (long) (victim_size -  nb));

            if (remainder_size >= (long)(sizeof(struct malloc_chunk))) {
                --idx;
                break;
            } else if (remainder_size >= 0) {
                {                                                                                bck = victim->bk;                                                                    fwd = victim->fd;                                                                    fwd->bk =  bck;                                                                   bck->fd =  fwd;                                                                };
                (((mchunkptr)(((char *)(victim)) + ( victim_size)))->size |= 0x1);
                func_0029AF68(reent_ptr);
                return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
            }
        }

        ++idx;
    }

    if ((victim = (((mbinptr)((char *)&(D_003FA2A8[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->fd) != (((mbinptr)((char *)&(D_003FA2A8[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))) {
        victim_size = ((victim)->size & ~((0x1 | 0x2)));
        remainder_size = (sizeof (long) > sizeof (INTERNAL_SIZE_T) && victim_size <  nb    ? -(long) ( nb - victim_size)                               : (long) (victim_size -  nb));

        if (remainder_size >= (long)(sizeof(struct malloc_chunk))) {
            remainder = ((mchunkptr)(((char *)(victim)) + ( nb)));
            ((victim)->size = ( nb | 0x1));
            {                                                                               (((mbinptr)((char *)&(D_003FA2A8[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->fd = (((mbinptr)((char *)&(D_003FA2A8[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->bk =  remainder;                                 remainder->fd = remainder->bk = (((mbinptr)((char *)&(D_003FA2A8[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))));                                             };
            ((remainder)->size = ( remainder_size | 0x1));
            (((mchunkptr)((char *)(remainder) + ( remainder_size)))->prev_size = ( remainder_size));
            func_0029AF68(reent_ptr);
            return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
        }

        ((((mbinptr)((char *)&(D_003FA2A8[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->fd = (((mbinptr)((char *)&(D_003FA2A8[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->bk = (((mbinptr)((char *)&(D_003FA2A8[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))));

        if (remainder_size >= 0) {
            (((mchunkptr)(((char *)(victim)) + ( victim_size)))->size |= 0x1);
            func_0029AF68(reent_ptr);
            return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
        }

        {                                                                               if ( victim_size < 512)                                                    {                                                                                remainder_index = (((unsigned long)( victim_size)) >> 3);                                                      ((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size) |= ((unsigned long)1 << ( remainder_index / 4)));                                                            bck = ((mbinptr)((char *)&(D_003FA2A8[2 * ( remainder_index) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))));                                                              fwd =  bck->fd;                                                                  victim->bk =  bck;                                                                   victim->fd =  fwd;                                                                    fwd->bk =  bck->fd = victim;                                                        }                                                                             else                                                                          {                                                                                remainder_index = (((((unsigned long)( victim_size)) >> 9) ==    0) ?       (((unsigned long)( victim_size)) >>  3):  ((((unsigned long)( victim_size)) >> 9) <=    4) ?  56 + (((unsigned long)( victim_size)) >>  6):  ((((unsigned long)( victim_size)) >> 9) <=   20) ?  91 + (((unsigned long)( victim_size)) >>  9):  ((((unsigned long)( victim_size)) >> 9) <=   84) ? 110 + (((unsigned long)( victim_size)) >> 12):  ((((unsigned long)( victim_size)) >> 9) <=  340) ? 119 + (((unsigned long)( victim_size)) >> 15):  ((((unsigned long)( victim_size)) >> 9) <= 1364) ? 124 + (((unsigned long)( victim_size)) >> 18):                                           126);                                                            bck = ((mbinptr)((char *)&(D_003FA2A8[2 * ( remainder_index) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))));                                                              fwd =  bck->fd;                                                                  if ( fwd ==  bck) ((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size) |= ((unsigned long)1 << ( remainder_index / 4)));                                             else                                                                          {                                                                               while ( fwd !=  bck &&  victim_size < (( fwd)->size & ~((0x1 | 0x2))))  fwd =  fwd->fd;                             bck =  fwd->bk;                                                                }                                                                             victim->bk =  bck;                                                                   victim->fd =  fwd;                                                                    fwd->bk =  bck->fd = victim;                                                        }                                                                           };
    }

    if ((block = ((unsigned long)1 << (idx / 4))) <= (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size)) {
        if ((block & (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size)) == 0) {
            idx = (idx & ~(4 - 1)) + 4;
            block <<= 1;
            while ((block & (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size)) == 0) {
                idx += 4;
                block <<= 1;
            }
        }

        for (;;) {
            startidx = idx;
            q = bin = ((mbinptr)((char *)&(D_003FA2A8[2 * (idx) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))));

            do {
                for (victim = ((bin)->bk); victim != bin; victim = victim->bk) {
                    victim_size = ((victim)->size & ~((0x1 | 0x2)));
                    remainder_size = (sizeof (long) > sizeof (INTERNAL_SIZE_T) && victim_size <  nb    ? -(long) ( nb - victim_size)                               : (long) (victim_size -  nb));

                    if (remainder_size >= (long)(sizeof(struct malloc_chunk))) {
                        remainder = ((mchunkptr)(((char *)(victim)) + ( nb)));
                        ((victim)->size = ( nb | 0x1));
                        {                                                                                bck = victim->bk;                                                                    fwd = victim->fd;                                                                    fwd->bk =  bck;                                                                   bck->fd =  fwd;                                                                };
                        {                                                                               (((mbinptr)((char *)&(D_003FA2A8[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->fd = (((mbinptr)((char *)&(D_003FA2A8[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->bk =  remainder;                                 remainder->fd = remainder->bk = (((mbinptr)((char *)&(D_003FA2A8[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))));                                             };
                        ((remainder)->size = ( remainder_size | 0x1));
                        (((mchunkptr)((char *)(remainder) + ( remainder_size)))->prev_size = ( remainder_size));
                        func_0029AF68(reent_ptr);
                        return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
                    } else if (remainder_size >= 0) {
                        (((mchunkptr)(((char *)(victim)) + ( victim_size)))->size |= 0x1);
                        {                                                                                bck = victim->bk;                                                                    fwd = victim->fd;                                                                    fwd->bk =  bck;                                                                   bck->fd =  fwd;                                                                };
                        func_0029AF68(reent_ptr);
                        return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
                    }
                }

                bin = ((mbinptr)((char *)(bin) + 2 * sizeof(mbinptr)));

                if (idx < 63) {
                    bin = ((mbinptr)((char *)(bin) + 2 * sizeof(mbinptr)));
                    ++idx;
                }
            } while ((++idx & (4 - 1)) != 0);

            do {
                if ((startidx & (4 - 1)) == 0) {
                    (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size) &= ~block;
                    break;
                }
                --startidx;
                q = ((mbinptr)((char *)(q) - 2 * sizeof(mbinptr)));
            } while (((q)->fd) == q);

            if ((block <<= 1) <= (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size) && (block != 0)) {
                while ((block & (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size)) == 0) {
                    idx += 4;
                    block <<= 1;
                }
            } else
                break;
        }
    }

    remainder_size = (sizeof (long) > sizeof (INTERNAL_SIZE_T) && (((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size & ~((0x1 | 0x2))) <  nb    ? -(long) ( nb - (((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size & ~((0x1 | 0x2))))                               : (long) ((((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size & ~((0x1 | 0x2))) -  nb));
    if ((((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size & ~((0x1 | 0x2))) < nb || remainder_size < (long)(sizeof(struct malloc_chunk))) {
        func_0029A420(reent_ptr, nb);
        remainder_size = (sizeof (long) > sizeof (INTERNAL_SIZE_T) && (((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size & ~((0x1 | 0x2))) <  nb    ? -(long) ( nb - (((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size & ~((0x1 | 0x2))))                               : (long) ((((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size & ~((0x1 | 0x2))) -  nb));
        if ((((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size & ~((0x1 | 0x2))) < nb || remainder_size < (long)(sizeof(struct malloc_chunk))) {
            func_0029AF68(reent_ptr);
            return 0;
        }
    }

    victim = (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd);
    ((victim)->size = ( nb | 0x1));
    (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd) = ((mchunkptr)(((char *)(victim)) + ( nb)));
    (((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size = ( remainder_size | 0x1));
    func_0029AF68(reent_ptr);
    return ((void *)((char *)(victim) + 2 * (sizeof(INTERNAL_SIZE_T))));
}
