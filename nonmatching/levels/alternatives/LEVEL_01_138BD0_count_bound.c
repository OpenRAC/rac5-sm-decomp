/* USA optional-record callback. The original selects the larger of
 * the nonzero count and eight, then writes bytes at 0x26, 0x25 and
 * 0x24. Measured on twelve placements. The representative C still
 * differs in 27 words after masking relocation fields; recover the
 * search loop order and shared exit before retrying.
 */

typedef struct Entry {
    char pad_00[0x24];
    unsigned int key;
    char pad_28[8];
    unsigned int count;
    char pad_34[0x44 - 0x34];
} Entry;

typedef struct Table {
    char pad_00[0x34];
    Entry *entries;
    unsigned int n;
} Table;

typedef struct Rec {
    char pad_00[0x20];
    Entry *entry;
    unsigned char b24;
    unsigned char b25;
    unsigned char b26;
} Rec;

typedef struct Obj {
    char pad_00[0x58];
    Rec *rec;
} Obj;

extern Table *D_00206D90;

static __inline__ unsigned int *Max(unsigned int *a, unsigned int *b)
{
    if (*a < *b) {
        return b;
    }
    return a;
}

static __inline__ Entry *find_entry(Table *t, unsigned int key)
{
    Entry *cur;
    unsigned int i;

    for (i = 0; i < t->n; i++) {
        cur = &t->entries[i];
        if (cur->key == key) {
            return cur;
        }
    }
    return 0;
}

int func_138BD0(Obj *o)
{
    Rec *r = o->rec;
    Entry *e;
    unsigned int cap;

    e = find_entry(D_00206D90, 0x462E4E09);
    r->entry = e;
    if (e == 0) {
        return 0;
    }
    if (e->count == 0) {
        return 0;
    }
    cap = 8;
    r->entry = e;
    {
        unsigned char selected = *(unsigned char *)Max(&r->entry->count, &cap);
        r->b26 = 0;
        r->b25 = selected;
        r->b24 = 0;
    }
    return 1;
}
