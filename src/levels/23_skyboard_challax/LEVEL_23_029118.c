/* RAC5 role
 * Symbol: func_029118
 * Name: LinkRecordsToOwnerBlocks
 * Kind: inferred
 * Subsystem: Level data / Record setup
 * Confidence: low
 * Behavior: Walks the entries named by the byte list in D_001FEBF0 and every
 *   variable-size record of each entry. It gives each record the next 72-byte
 *   owner block, whose pointer is set to D_001C78B0 and whose byte at +0x45 is
 *   cleared, clears one bit in the record mask when the item asks for it, and
 *   writes a new flag halfword to the pool slot of the record handle when the
 *   handle is valid. It ends with one call on the object in D_001FED04 and
 *   clears the first word there.
 * Evidence: The pool slot is found in D_001FCBDC from the bank byte and the
 *   index of the handle, and an index of 0xFFFF means no slot. The flag value
 *   keeps one inverted bit of the record at bit 5. func_02FE58 only forwards
 *   its argument. What the records and the owner blocks stand for is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x029118; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x029118 */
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

extern Root *D_001DA190;
extern Tab D_001FEBF0;
extern Aux D_001FED04;
extern Pool D_001FCBDC[];
extern void func_02FE58(void *p);
extern int D_001C78B0;

static __inline__ Slot *GetSlot(Hnd *h)
{
    Pool *p = &D_001FCBDC[h->sel];

    return &p->slots[h->idx];
}

static __inline__ void SetFlags(Hnd *h, int v)
{
    if (h->idx != 0xFFFF)
        GetSlot(h)->flags = v;
}

void func_029118(void)
{
    int i;
    int j;
    int cnt;
    Ent *ents;
    Blk *blk;
    Tab *t;

    ents = D_001DA190->ents;
    t = &D_001FEBF0;
    cnt = t->count;
    blk = t->blks;
    for (i = 0; i < cnt; i++) {
        Ent *e = &ents[D_001FEBF0.ids[i]];
        Rec *r = e->recs;
        Item *item = &D_001FEBF0.items[i];
        int n = e->count;
        for (j = 0; j < n; j++) {
            int v;
            blk->ptr = &D_001C78B0;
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
    func_02FE58(&D_001FED04.arg);
    D_001FED04.z = 0;
}
