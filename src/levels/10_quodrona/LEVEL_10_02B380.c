/* RAC5 role
 * Symbol: func_02B380
 * Name: LinkRecordsToOwnerBlocks
 * Kind: inferred
 * Subsystem: Level data / Record setup
 * Confidence: low
 * Behavior: Walks the entries named by the byte list in D_0023AB70 and every
 *   variable-size record of each entry. It gives each record the next 72-byte
 *   owner block, whose pointer is set to D_001FD4B0 and whose byte at +0x45 is
 *   cleared, clears one bit in the record mask when the item asks for it, and
 *   writes a new flag halfword to the pool slot of the record handle when the
 *   handle is valid. It ends with one call on the object in D_0023AC84 and
 *   clears the first word there.
 * Evidence: The pool slot is found in D_00238B5C from the bank byte and the
 *   index of the handle, and an index of 0xFFFF means no slot. The flag value
 *   keeps one inverted bit of the record at bit 5. func_034DD8 only forwards
 *   its argument. What the records and the owner blocks stand for is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x02B380; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x02B380 */
typedef struct Hnd { unsigned short idx; unsigned char kind; unsigned char sel; } Hnd;
typedef struct Blk Blk;
typedef struct Rec {
    unsigned char pad0[0x54];
    Hnd h;
    Blk *owner;
    unsigned char pad5C[5];
    unsigned char flag;
    unsigned char n;
    unsigned char mask;
    struct { int a, b; } ext[1];
} Rec;

typedef struct Ent {
    unsigned char pad0[0x10];
    Rec *recs;
    int count;
} Ent;

typedef struct Root {
    unsigned char pad[0x24];
    Ent *ents;
} Root;

typedef struct Item {
    int pad0[2];
    int bit;
    int pad;
} Item;

struct Blk {
    unsigned char pad[0x40];
    int *ptr;
    unsigned char pad44;
    unsigned char b45;
    unsigned char pad46[2];
};

typedef struct Tab {
    Item *items;
    int count;
    unsigned char ids[0x100];
    Blk *blks;
} Tab;

typedef struct Aux {
    int z;
    int pad;
    int arg;
} Aux;
typedef struct Slot { int a, b; unsigned short flags; unsigned short pad; int c; } Slot;
typedef struct Pool { Slot *slots; char pad[0x64]; } Pool;

extern Root *D_0020F9F0;
extern Tab D_0023AB70;
extern Aux D_0023AC84;
extern Pool D_00238B5C[];
extern void func_034DD8(void *p);
extern int D_001FD4B0;

static __inline__ Slot *GetSlot(Hnd *h)
{
    Pool *p = &D_00238B5C[h->sel];

    return &p->slots[h->idx];
}

static __inline__ void SetFlags(Hnd *h, int v)
{
    if (h->idx != 0xFFFF)
        GetSlot(h)->flags = v;
}

void func_02B380(void)
{
    int i;
    int j;
    int cnt;
    Ent *ents;
    Blk *blk;
    Tab *t;

    ents = D_0020F9F0->ents;
    t = &D_0023AB70;
    cnt = t->count;
    blk = t->blks;
    for (i = 0; i < cnt; i++) {
        Ent *e = &ents[D_0023AB70.ids[i]];
        Rec *r = e->recs;
        Item *item = &D_0023AB70.items[i];
        int n = e->count;
        for (j = 0; j < n; j++) {
            int v;
            blk->ptr = &D_001FD4B0;
            blk->b45 = 0;
            if (item->bit >= 0) {
                r->mask = ~(1 << item->bit);
            }
            r->h.kind = 2;
            r->owner = blk;
            v = (~r->flag & 1) << 5;
            v |= 0x4202;
            v &= ~0x4000;
            v &= ~2;
            SetFlags(&r->h, v | 0x701);
            blk++;
            r = (Rec *)((char *)r + 0x64 + r->n * 8);
        }
    }
    func_034DD8(&D_0023AC84.arg);
    D_0023AC84.z = 0;
}
