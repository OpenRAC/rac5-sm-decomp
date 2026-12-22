/* RAC5 role
 * Symbol: func_184D78
 * Name: InitCrateBoundsForLevel
 * Kind: descriptive
 * Subsystem: Crates / Bounds registration
 * Confidence: medium
 * Behavior: Clears one field of every group record, then visits all crate
 *   items of the manager. Each item is reset and linked to the manager, its
 *   bounds link gets kind 2 and id 0xFFFF, and items that pass a
 *   persistent-bit test have three state bits rewritten. A second pass
 *   registers an axis-aligned box for every active item, centred half a height
 *   away from its position. Both slot entries are set to -1 and a small global
 *   state record is reset.
 * Evidence: func_016D50 tests one bit per 0x80-byte item in a bit array,
 *   func_0FA188 computes box extents from the three item axes and the size
 *   vector D_001D9718, and func_0857A0 inserts the box in the pool D_001DE778.
 *   The name crate comes from the 0x80-byte item layout shared with other
 *   crate code and is not proven here.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x184D78; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x184D78 */
typedef struct Ent {
    char pad0[0xB4];
    int f_b4;
    char padB8[4];
} Ent;
typedef struct Link {
    unsigned short id;
    char kind;
    char f3;
    int item;
} Link;
typedef struct Item {
    float p0[3];
    char pad0C[4];
    float h[3];
    char pad1C[4];
    float ext[3];
    char pad2C[4];
    float c[3];
    unsigned int flags;
    char pad40[0x10];
    void *owner;
    char pad54[4];
    Link *link;
    char pad5C[8];
    union {
        unsigned int w;
        struct {
            unsigned a : 1;
            unsigned b : 2;
            unsigned g3 : 2;
            unsigned c : 1;
            unsigned g6 : 9;
            unsigned d : 1;
            unsigned e : 1;
        } f;
    } f64;
    char pad68[0x10];
    unsigned char f78;
    char pad79[7];
} Item;
typedef struct Info {
    char pad0[0xC];
    Item *items;
    char pad10[0x20];
    int count2;
    char pad34[8];
    unsigned char count1;
} Info;
typedef struct Obj {
    char pad0[4];
    Info *info;
    Ent *ents;
    char padC[0x2C];
    int slots[2];
    int pad40;
    int f44;
} Obj;
typedef struct Glob {
    char pad0[0x10];
    char f10;
    char f11;
    char pad12[2];
    int f14;
} Glob;

extern Glob D_002E5BF8;
extern char D_001D9718[];
extern char D_001DE778[];
extern int func_016D50(Item *it);
extern void func_184D60(Item *it);
extern void func_0FA188(float *out, char *d, float *a, float *b, float *c);
extern void func_0857A0(char *d, Link *l, float *mn, float *mx, unsigned int flags);

static __inline__ unsigned int itemInactive(Item *it)
{
    unsigned int f = it->f64.w & 0x2F;
    unsigned int g = it->f78;
    return (f ^ 1) | (g & 0x18);
}

static __inline__ void registerBounds(Link *l, float *mn, float *mx, unsigned int flags)
{
    func_0857A0(D_001DE778, l, mn, mx, flags);
}

static __inline__ void boxExtents(float *o, char *d, Item *it)
{
    func_0FA188(o, d, it->p0, it->h, it->ext);
}

static __inline__ void addScaled(float *d, float *a, float *b, float k)
{
    d[0] = a[0] + b[0] * k;
    d[1] = a[1] + b[1] * k;
    d[2] = a[2] + b[2] * k;
}

static __inline__ void centerBounds(float *lo, float *hi, float *c, float *e)
{
    lo[0] = c[0] - e[0];
    hi[0] = c[0] + e[0];
    lo[1] = c[1] - e[1];
    hi[1] = c[1] + e[1];
    lo[2] = c[2] - e[2];
    hi[2] = c[2] + e[2];
}

void func_184D78(Obj *o)
{
    Info *info;
    Ent *e;
    Ent *eend;
    Item *it;
    Item *base;
    Item *end;
    Item *it2;
    Item *end2;
    int n2;
    Link *l;
    unsigned int i;
    int *sp;
    float lo[4];
    float hi[4];
    float ext[4];
    float c[4];

    info = o->info;
    e = o->ents;
    base = info->items;
    n2 = info->count2;
    for (eend = e + info->count1; e != eend; e++)
        e->f_b4 = 0;
    it = base;
    end = base + n2;
    sp = o->slots;
    for (; it != end; it++) {
        if (func_016D50(it)) {
            it->f64.f.a = 0;
            it->f64.f.b = 0;
            it->f64.f.c = 1;
        }
        it->owner = o;
        it->f64.f.e = 1;
        it->f64.f.d = 1;
        func_184D60(it);
        l = it->link;
        l->item = (int)it;
        l->kind = 2;
        l->id = 0xFFFF;
    }
    it2 = base;
    end2 = it2 + n2;
    for (; it2 != end2; it2++) {
        if (!itemInactive(it2)) {
            boxExtents(ext, D_001D9718, it2);
            addScaled(c, it2->c, it2->h, -0.5f);
            centerBounds(lo, hi, c, ext);
            l = it2->link;
            l->f3 = 0;
            registerBounds(l, lo, hi, 0x181);
        }
    }
    for (i = 0; i < 2; i++)
        sp[i] = -1;
    o->f44 = 0;
    D_002E5BF8.f14 = 0;
    D_002E5BF8.f10 = 1;
    D_002E5BF8.f11 = 0;
}
