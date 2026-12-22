/* RAC5 role
 * Symbol: func_1D3C20
 * Name: StoneIdol::activate
 * Kind: descriptive
 * Subsystem: Actors / Stone idol
 * Confidence: high
 * Behavior: Returns 0 when the stored progress has reached the limit of this
 *   idol, when a required linked object or path cannot be resolved, or when
 *   the ground test func_014AA0 fails. Otherwise it resets the collision
 *   proxy. In mode 0 it also claims one of eight slots of its base object and
 *   registers the proxy with the collision grid. It then joins its group, sets
 *   the start mode, installs the update callback and returns 1.
 * Evidence: The class table names this slot StoneIdol::activate. func_1D4F90
 *   is stored as the update callback, func_181020 is the twelve-slot claim
 *   routine, and func_09BC40 inserts the proxy into the D_00246BF8 grid. What
 *   the slots control is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D3C20; one complete USA placement
 */

/* LEVEL_02.REL:0x1D3C20 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Part {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Idol Idol;

typedef struct Setup {
    char pad00[0x2C];
    char *region;
    Idol *target;
    Idol *base;
    Idol *group;
    char *trigger;
    char *path;
    char pad44[5];
    unsigned char slot;
    unsigned char member;
    char pad4B;
    unsigned char limit;
    unsigned char limited;
} Setup;

typedef struct Slot {
    Idol *owner;
    Setup *setup;
    char pad08[8];
    float radius;
    char pad14[4];
} Slot;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char grid;
    Idol *owner;
    struct Proxy **link;
} Proxy;

typedef struct Hooks {
    char pad00[0xDC];
    void (*update)(Idol *o);
} Hooks;

struct Idol {
    char pad00[0x30];
    Vec4 pos;
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[2];
    Hooks *hooks;
    char pad4C[8];
    Setup *setup;
    Proxy *proxy;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x10];
    unsigned int kind_flags;
};

typedef struct Grid {
    char pad00[0x68];
} Grid;

extern char *D_0021BD54;
extern Grid D_00246BF8[];

extern int func_0199C0(void *a, void *b, unsigned short *c, unsigned char *d);
extern int func_030090(Setup *setup, Idol *o);
extern int func_014AA0(Vec4 *pos, float *out, int mode, float range);
extern int func_181020(Idol *group, Idol *o, Setup *setup, float low, float high);
extern void func_1D4568(Idol *o, int from, int to);
extern void func_1D4F90(Idol *o);
extern int func_088610(Vec4 *low, Vec4 *high, Idol *o);
extern void func_09BC40(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ int ResolveObject(Idol **slot)
{
    unsigned int offset = (unsigned int)*slot;
    Idol *o;

    if (offset == 0)
        return 0;
    o = (Idol *)(D_0021BD54 + offset);
    if (o->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = o;
    return 1;
}

static __inline__ int Resolve(char **slot)
{
    unsigned int offset = (unsigned int)*slot;

    if (offset == 0)
        return 0;
    *slot = D_0021BD54 + offset;
    return 1;
}

static __inline__ int ClaimSlot(Idol *base, Idol *o, Setup *setup)
{
    Slot *slots = (Slot *)base->setup;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 8; i++) {
        if (o == slots[i].owner)
            return i;
    }
    for (j = 0; j < 8; j++) {
        if (slots[j].owner == 0) {
            slots[j].owner = o;
            slots[j].setup = setup;
            slots[j].radius = 0.8f;
            return j;
        }
    }
    return 255;
}

static __inline__ unsigned int ProxyFlags(Idol *o)
{
    unsigned int bits;
    unsigned int keep;
    unsigned int plain;
    Part *part;

    part = &o->model->parts[o->part];
    keep = o->flags & 0x1420;
    plain = keep | 1;
    bits = keep | 0x81;
    if (part->w0C == 0)
        bits = plain;
    if (part->w10 != 0)
        bits |= 0x100;
    if (part->w14 != 0)
        bits |= 0x200;
    if (o->model->kind == 1)
        bits |= 0x800;
    if ((o->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static __inline__ int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Link(Proxy *proxy, int grid, Vec4 *low, Vec4 *high, unsigned int flags)
{
    proxy->grid = grid;
    func_09BC40(&D_00246BF8[grid], proxy, low, high, flags);
}

static __inline__ void Register(Proxy *proxy, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_088610(&low, &high, proxy->owner))
        Link(proxy, IsLarge(&low, &high), &low, &high, flags);
}

static __inline__ void InitProxy(Proxy *proxy, Idol *o)
{
    proxy->kind = 2;
    proxy->owner = o;
    proxy->link = 0;
    proxy->next = 0;
}

int func_1D3C20(Idol *o)
{
    Setup *setup = o->setup;
    Proxy *proxy;
    unsigned char progress;

    if (setup->limited) {
        if (func_0199C0(0, 0, 0, &progress) && progress >= setup->limit)
            return 0;
    }
    if (!Resolve(&setup->region))
        return 0;
    if (!func_030090(setup, o))
        return 0;
    if (!ResolveObject(&setup->group))
        return 0;
    if (!ResolveObject(&setup->target))
        return 0;
    if (!ResolveObject(&setup->base))
        setup->slot = 255;
    if (o->mode == 1) {
        if (!Resolve(&setup->trigger))
            return 0;
        if (!Resolve(&setup->path))
            return 0;
    }
    if (o->mode >= 2)
        return 0;
    if (!func_014AA0(&o->pos, 0, 1, 0.2f))
        return 0;
    proxy = o->proxy;
    o->flags |= 0x1000;
    InitProxy(proxy, o);
    if (o->mode == 0) {
        setup->slot = ClaimSlot(setup->base, o, setup);
        Register(proxy, ProxyFlags(o) | 0x10);
    }
    setup->member = func_181020(setup->group, o, setup, 0.35f, 0.35f);
    func_1D4568(o, 255, o->mode);
    o->kind_flags = (o->kind_flags & 0xFFF0FFFF) | 0x20000;
    o->hooks->update = func_1D4F90;
    return 1;
}
