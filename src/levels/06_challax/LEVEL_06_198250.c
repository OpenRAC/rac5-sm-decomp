/* RAC5 role
 * Symbol: func_198250
 * Name: SentryTurret01Activate
 * Kind: descriptive
 * Subsystem: Enemies / Activation
 * Confidence: high
 * Behavior: Activation callback of a sentry turret. It clears the 0x3C-byte
 *   record, installs func_199748 in the class table and turns four stored link
 *   offsets into pointers, returning 0 when one of the first two is missing.
 *   With a parent link it adds the turret to the parent's child list with
 *   func_199BF8 as callback, or runs that callback at once when the parent
 *   cannot be resolved. It then sets the draw and record fields and returns 1.
 * Evidence: The level's class table lists this function as the activate slot
 *   of SentryTurret01. func_15EB70 appends a member and a callback value to an
 *   object's child list, whose limit of 12 is tested here. The meaning of the
 *   record fields set at the end is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x198250; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x198250 */
typedef struct Obj Obj;

typedef struct {
    unsigned int first;
    unsigned int second;
    unsigned int parent;
    unsigned int fourth;
} Links;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    char pad03;
    Obj *owner;
    char pad08[0x20];
    int w28;
    int w2C;
    char pad30[8];
    unsigned char b38;
} Proxy;

typedef struct {
    Obj *members[12];
    int values[12];
    unsigned char count;
} Children;

typedef struct {
    char pad00[0xDC];
    void (*fn)(void *);
} Class;

struct Obj {
    char pad00[0x46];
    unsigned char b46;
    char pad47;
    Class *cls;
    char pad4C[8];
    Links *links;
    void *data;
    char pad5C[8];
    int flags;
    char pad68[0xE];
    unsigned char b76;
    unsigned char b77;
    unsigned int w78;
};

extern unsigned char *D_001F5994;
extern void *memset(void *s, int c, unsigned int n);
extern void func_199748(void *p);
extern void func_199BF8(Obj *o);
extern void func_15EB70(char *object, char *member, int value);

static __inline__ int Reloc(unsigned int *slot)
{
    if (*slot == 0) {
        return 0;
    }
    *slot = (unsigned int)(D_001F5994 + *slot);
    return 1;
}

static __inline__ int Rebase(unsigned int *slot)
{
    unsigned char *p;

    if (*slot == 0) {
        return 0;
    }
    p = D_001F5994 + *slot;
    if (*(unsigned int *)(p + 0x40) == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)p;
    return 1;
}

static __inline__ void Relink(unsigned int *slot, void (*cb)(Obj *), Obj *o)
{
    Obj *c;

    if (Rebase(slot)) {
        c = *(Obj **)slot;
        if (((Children *)c->data)->count < 12) {
            func_15EB70((char *)c, (char *)o, (int)cb);
        }
    } else if (cb != 0) {
        cb(o);
    }
}

int func_198250(Obj *o)
{
    Links *links;
    Proxy *p;

    p = (Proxy *)o->data;
    links = o->links;
    memset(p, 0, 0x3C);
    o->cls->fn = func_199748;
    o->flags |= 0x1000;
    if (!Rebase(&links->first)) {
        return 0;
    }
    if (!Reloc(&links->second)) {
        return 0;
    }
    if (links->parent != 0) {
        Relink(&links->parent, func_199BF8, o);
        o->flags &= ~0x20;
        o->flags &= ~0x10;
    }
    Rebase(&links->fourth);
    o->b77 = 0x20;
    o->b46 = 0;
    o->b76 = 0x20;
    o->w78 = (o->w78 & 0xFFF0FFFF) | 0x20000;
    p->handle = 0xFFFF;
    p->w2C = 0;
    p->w28 = 1;
    p->kind = 2;
    p->owner = o;
    p->b38 = 0;
    return 1;
}
