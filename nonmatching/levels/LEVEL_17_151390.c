/* USA LEVEL_17:151390, 412-byte candidate; measured 11 December 2026.
 * Profile gnu-ee-trial, assembler ps2eeas; options: default. Compiled 408
 * bytes, 81 of 103 words (67 with the gnu-ee-trial assembler); first
 * difference +0xB8. No matching credit.
 * Remaining issue: block layout of the not-found return. Retail keeps the
 * return-zero block between the branch over it and the final check; GCC
 * moves it next to the epilogue so the found path falls into the check.
 * Early return, else-first ordering, a guarded do/while, a goto loop, one
 * result variable, an inline search helper, -fno-expensive-optimizations,
 * -fno-gcse and -fno-cse-follow-jumps leave it unchanged.
 * Reopen with a source structure whose exit block GCC does not relocate.
 */
typedef struct Entry {
    char pad0[0x62];
    unsigned char extra;
} Entry;

typedef struct Rec {
    unsigned int key;
    char pad4[0xC];
    Entry *entries;
    unsigned int count;
} Rec;

typedef struct Table {
    char pad0[0x24];
    Rec *recs;
    unsigned int count;
} Table;

typedef struct Slot {
    Entry *entry;
    float timer;
    int pad8;
} Slot;

typedef struct Data {
    Slot slots[0x20];
    int used;
} Data;

typedef struct Obj {
    char pad0[0x58];
    Data *data;
} Obj;

extern Table *D_001A7EA0;
extern Obj *D_001B11D4;
extern void *memset(void *, int, unsigned int);
extern int rand(void);
extern unsigned int func_112590(void);
extern void func_076A90(Entry *e);

static __inline__ float Rand_Range(float lo, float hi)
{
    return (float)rand() * 4.656613e-10f * (hi - lo) + lo;
}

int func_151390(Obj *o)
{
    Rec *found = 0;
    Data *data;
    unsigned int i;

    data = o->data;
    for (i = 0; i < D_001A7EA0->count; i++) {
        Rec *r = &D_001A7EA0->recs[i];
        if (r->key == 0xD6A9D80B) {
            found = r;
            break;
        }
    }
    memset(data, 0, 0x184);
    if (found) {
        Entry *e = found->entries;
        unsigned int n;

        for (n = 0; n < found->count; n++) {
            if (func_112590() == 0) {
                data->slots[n].entry = e;
                data->slots[n].timer = Rand_Range(5.0f, 10.0f);
            } else {
                func_076A90(e);
            }
            e = (Entry *)((char *)e + 0x64 + e->extra * 8);
        }
        data->used = n;
    } else {
        return 0;
    }
    if (func_112590() != 0)
        return -1;
    D_001B11D4 = o;
    return 1;
}
