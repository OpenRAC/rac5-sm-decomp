/* RAC5 role
 * Symbol: func_1BDA40
 * Name: ActivateRazorback
 * Kind: descriptive
 * Subsystem: Level 02 / Razorback
 * Confidence: medium
 * Behavior: Activates the actor. It clears the actor's state record, then
 *   returns 0 unless the owner's fields meet the needs of the actor's mode:
 *   mode 0 queries a height, modes 1 and 3 need a target of kind 2, mode 3
 *   also needs a third field, and mode 4 needs a target. It then sets a 0.5
 *   table value and several flags, starts a segment effect, resolves the
 *   optional link or runs a fallback, installs two callbacks and returns 1.
 * Evidence: The class callback table names this body Razorback::activate;
 *   func_014AA0 returns the result of a height query and func_0133D0
 *   initialises a two-point record. func_1C0860 and func_1C0BA8 are stored as
 *   callbacks. The meaning of the modes and of the table value is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1BDA40; one complete USA placement
 */

/* LEVEL_02.REL:0x1BDA40 */
typedef unsigned char u8;

typedef struct Actor Actor;

typedef struct {
    char pad00[0x60];
    u8 kind;
} LinkInfo;

typedef struct {
    char pad00[0x40];
    int ready;
    char pad44[0x58 - 0x44];
    LinkInfo *info;
} Link;

typedef struct {
    char pad00[0x14];
    unsigned short kind;
} Target;

typedef struct {
    char pad00[0x2C];
    int w2C;
    Target *target;
    int w34;
    Link *link;
    int w3C;
    char pad40[4];
    u8 b44;
} Owner;

typedef struct {
    char pad00[0x28];
    float f28;
    char pad2C[0x34 - 0x2C];
} Entry;

typedef struct {
    char pad00[4];
    Entry *entries;
} Table;

typedef struct {
    char pad00[0xDC];
    void (*onDC)(struct Actor *o);
    void (*onE0)(struct Actor *o);
} Hooks;

typedef struct {
    char pad00[0x44];
    char seg[0x94 - 0x44];
} State;

struct Actor {
    char pad00[0x30];
    float pos[3];
    char pad3C[4];
    Table *table;
    u8 entry;
    u8 mode;
    char pad46[2];
    Hooks *hooks;
    char pad4C[8];
    Owner *owner;
    State *state;
    char pad5C[8];
    int flags;
    char pad68[0x78 - 0x68];
    unsigned int w78;
};

extern int D_0021BD54;
extern void *memset(void *p, int c, unsigned int n);
extern int func_030188(Owner *owner, Actor *o);
extern void func_090250(void *p, int b, int c);
extern int func_092660(Hooks *hooks, void *state);
extern int func_014AA0(float *pos, float *out, int mode, float f);
extern void func_0133D0(char *seg, Actor *o, int mode, int val);
extern void func_183A70(Link *link, Actor *o, int);
extern void func_1BEC90(Actor *o);
extern void func_1BEE60(Actor *o, int b, int mode);
extern void func_1C0860(Actor *o);
extern void func_1C0BA8(Actor *o);

static __inline__ int Relocate(int *p)
{
    int v = *p;
    int ok;
    Link *t;

    if (v == 0) {
        ok = 0;
    } else {
        t = (Link *)(D_0021BD54 + v);
        if (t->ready == 0) {
            *p = 0;
            ok = 0;
        } else {
            *p = (int)t;
            ok = 1;
        }
    }
    return ok;
}

static __inline__ void Attach(Link **link, Actor *o, void (*fallback)(Actor *))
{
    if (Relocate((int *)link)) {
        if ((*link)->info->kind < 0xC)
            ((void (*)(Link *link, Actor *o))func_183A70)(*link, o);
    } else if (fallback != 0) {
        fallback(o);
    }
}

int func_1BDA40(Actor *o)
{
    State *st;
    Owner *owner;

    st = o->state;
    owner = o->owner;
    memset(st, 0, 0x94);
    if (owner->w2C == 0)
        return 0;
    if (func_030188(owner, o) != 1)
        return 0;
    func_090250(st, 0xF, 1);
    func_092660(o->hooks, st);
    if (o->mode == 0) {
        if (func_014AA0(o->pos, 0, 1, 2.0f) == 0)
            return 0;
    } else if (o->mode == 1 || o->mode == 3) {
        if (owner->target == 0)
            return 0;
        if (owner->target->kind != 2)
            return 0;
        if (o->mode == 3 && owner->w3C == 0)
            return 0;
    } else if (o->mode == 4) {
        if (owner->target == 0)
            return 0;
    } else {
        return 0;
    }
    o->table->entries[o->entry].f28 = 0.5f;
    o->w78 = (o->w78 & 0xFFF0FFFF) | 0x20000;
    o->flags = (o->flags & ~0x20) | ((owner->b44 & 1) << 5) | 0x1000;
    func_0133D0(st->seg, o, 1, 0x10);
    if (owner->b44 == 0)
        Attach(&owner->link, o, func_1BEC90);
    o->hooks->onDC = func_1C0860;
    o->hooks->onE0 = func_1C0BA8;
    func_1BEE60(o, 0xFF, o->mode);
    return 1;
}
