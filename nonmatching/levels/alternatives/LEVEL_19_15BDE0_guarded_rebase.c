/* USA LEVEL_19.REL at 0x15BDE0. Retained Cowverter activation.
 * Pinned GNU tools link a 424-byte body against 416 retail bytes, with 90 differing words.
 * The first difference is at +0x0.
 * A null configuration offset exits before its relocation store.
 * Reopen after matching the lifetime of the rebasing result through the
 * helper-selection branch and the first registration stores.
 */

typedef union {
    unsigned int offset;
    char *reference;
} Ref;

typedef struct {
    char pad_00[4];
    Ref ref;
} Config;

extern char *D_001B5A24;
extern void func_076500(char *reference);

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Entry {
    char pad_00[0xC];
    int a;
    int b;
    int c;
    char pad_18[0x1C];
} Entry;

typedef struct Set {
    char pad_00[4];
    Entry *entries;
    char pad_08[0x37];
    unsigned char tag;
} Set;

typedef struct Obj Obj;

typedef struct Rec {
    unsigned short id;
    unsigned char kind;
    unsigned char size;
    Obj *owner;
    int property;
    unsigned char phase;
} Rec;

struct Obj {
    char pad_00[0x40];
    Set *set;
    unsigned char index;
    char pad_45[0xF];
    Config *config;
    Rec *rec;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xF];
    unsigned char mode;
};

typedef struct Slot {
    char pad[0x68];
} Slot;

extern Slot D_001DE578[];
extern unsigned int func_1135A8(void);
extern int func_0749E8(void *a, void *b, void *c);
extern void func_086308(Slot *slot, Rec *rec, Vec4 *first, Vec4 *second, unsigned int flags);

int func_15BDE0(Obj *o)
{
    Config *config = o->config;
    Rec *r;
    unsigned int mode;
    Entry *e;
    unsigned int base;
    unsigned int alt;
    unsigned int flags;
    unsigned int draw;
    float dx;
    float dz;
    Vec4 box0;
    Vec4 box1;
    int size;

    unsigned int offset = config->ref.offset;
    int linked = 0;
    if (offset != 0) {
        linked = 1;
        config->ref.reference = D_001B5A24 + offset;
    }
    if (!linked)
        return 0;
    mode = func_1135A8();
    if ((mode - 1) < 2) {
        func_076500(config->ref.reference);
        return -1;
    }
    r = o->rec;
    r->kind = 2;
    r->id = 0xFFFF;
    r->owner = o;
    base = o->flags & 0x1420;
    e = &o->set->entries[o->index];
    alt = base | 1;
    flags = base | 0x81;
    if (e->a == 0)
        flags = alt;
    if (e->b != 0)
        flags |= 0x100;
    if (e->c != 0)
        flags |= 0x200;
    if (o->set->tag == 1)
        flags |= 0x800;
    if ((o->flags >> 3) & 1)
        flags |= 0x400;
    draw = flags | 0x10;
    if (func_0749E8(&box0, &box1, o) != 0) {
        dx = box1.x - box0.x;
        dz = box1.z - box0.z;
        if (dx > 8.0f || dz > 8.0f)
            size = 1;
        else
            size = 0;
        r->size = size;
        func_086308(&D_001DE578[size], r, &box0, &box1, draw);
    }
    r->property = 0;
    r->phase = 3;
    o->mode = 0x60;
    return 1;
}
