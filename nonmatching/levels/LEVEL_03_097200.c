/* LEVEL_03:0x097200. Initializes a particle chain and sets its interval.
 * The local GNU replay with -mno-check-zero-division produced 88 bytes
 * with 10 of 22 word positions equal. The first word differs. Reopen when
 * the multiply and the halfword store can be scheduled in the retail order.
 */
typedef struct ParticleChain ParticleChain;
struct ParticleChain {
    ParticleChain *first, *last, *next, *previous;
    short entry;
    unsigned char kind;
    unsigned char interval;
};

typedef struct {
    char pad00[8];
    unsigned short divisor;
    char pad0a[30];
} ParticleRecord;

extern ParticleRecord D_002B314C[];
extern int D_002297E0[];

void func_097200(ParticleChain *chain, int entry, int kind)
{
    ParticleRecord *record;

    chain->entry = entry;
    record = &D_002B314C[entry];
    chain->first = chain;
    chain->last = chain;
    chain->next = chain;
    chain->previous = chain;
    chain->kind = kind;
    chain->interval = D_002297E0[kind] / record->divisor - 1;
}
