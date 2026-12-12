/* USA LEVEL_01:12BF28, 464-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default.
 * Compiled 464 bytes: 15 differing words; first difference +0x108. No matching credit.
 * Remaining issue: register allocation in the six-list relocation loop: retail keeps the
 * list index in a2 and its scaled offset in a0 and ends the loop with a plain branch whose
 * delay slot recomputes the offset; ours keeps the index in a1, the offset in a2 and uses a
 * branch-likely. Declaration orders, for/while/do-while, int/unsigned indexes, a list
 * temporary, typed 16-byte records, the relocation written in place and the other profiles
 * left it unchanged.
 * Reopen with a source hypothesis for the list loop lifetimes or new caller/type evidence.
 */

/* LEVEL_01:0x12BF28 -- returns an asset header: when already loaded, clears the top flag bit of every part of every entry; otherwise records the asset usage, checks the version, relocates every offset of the header in place and remembers it. */
typedef struct Part {
    int pad00[4];
    int field10;
    int pad14[3];
} Part;

typedef struct Item {
    int pad00[3];
    int target;
} Item;

typedef struct Entry {
    int pad00[2];
    Part *parts;
    Item *lists[6];
    char pad24[11];
    unsigned char counts[6];
    unsigned char partCount;
    char pad36[10];
} Entry;

typedef struct Header {
    Entry *entries;
    float version;
    unsigned char entryCount;
} Header;

typedef struct Owner {
    char pad00[0x68];
    int size;
    char pad6C[0x10];
    Header *loaded;
    char pad80[0x40];
    Header header;
} Owner;

extern void func_10F630(int type, int size);

static __inline__ Header *Relocate(Owner *self, Header *h)
{
    unsigned int i;
    unsigned int j;
    unsigned int k;
    Entry *e;

    if (h == 0)
        return 0;
    if (h->version != 15.0f)
        return 0;
    h->entries = (Entry *)((char *)h->entries + (int)h);
    for (i = 0; i < h->entryCount; i++) {
        e = &h->entries[i];
        for (j = 0; j < 6; j++) {
            if (e->lists[j] != 0) {
                e->lists[j] = (Item *)((char *)e->lists[j] + (int)h);
                for (k = 0; k < e->counts[j]; k++)
                    e->lists[j][k].target += (int)h;
            }
        }
        if (e->parts != 0)
            e->parts = (Part *)((char *)e->parts + (int)h);
    }
    self->loaded = h;
    return h;
}

Header *func_12BF28(Owner *self)
{
    Header *h;
    Entry *e;
    Entry *end;
    Part *p;
    Part *pend;

    if (self == 0)
        return 0;
    h = &self->header;
    if (self->loaded != 0) {
        for (e = h->entries, end = e + h->entryCount; e < end; e++) {
            if (e->parts != 0) {
                for (p = e->parts, pend = p + e->partCount; p < pend; p++)
                    p->field10 &= 0x7FFFFFFF;
            }
        }
        return self->loaded;
    }
    func_10F630(7, self->size);
    return Relocate(self, h);
}
