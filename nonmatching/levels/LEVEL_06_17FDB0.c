/* USA Lvl06MedicTurret initializer. The pinned compiler links 816
 * bytes against 796, with 198 differing words from +8. The named
 * memset call is at +0x30 in this form and +0x2C in retail.
 * Reopen with register and setup lifetimes that preserve that call site.
 */

typedef struct Actor Actor;

typedef struct {
    int effect;
    char pad04[0x34];
} EffectBlock;

typedef struct {
    unsigned short id;
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
    EffectBlock effect;
} Proxy;

typedef struct {
    char pad00[0x0C];
    int f0C;
    int f10;
    int f14;
    char pad18[0x1C];
} Entry;

typedef struct {
    char pad00[4];
    Entry *entries;
    char pad08[0x37];
    unsigned char f3F;
} Descriptor;

typedef struct {
    char pad00[0xDC];
    void (*draw)(Actor *object);
    void (*update)(Actor *object);
} Hooks;

typedef struct {
    void *marker;
    char pad04[4];
    Actor *control;
    void *path;
    Actor *actors[8];
    void *region;
    char pad34[2];
    unsigned char ready;
    unsigned char status;
    char animation[0x80];
    Actor *child;
    unsigned int required;
} Turret;

struct Actor {
    char pad00[0x40];
    Descriptor *descriptor;
    unsigned char index;
    unsigned char mode;
    char pad46[2];
    Hooks *hooks;
    char pad4C[8];
    Turret *state;
    Proxy *proxy;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Position;

typedef struct {
    char pad00[0x68];
} Pool;

extern char *D_001F5994;
extern Pool D_0021C478[];
extern const char D_00211C20[];
extern void *memset(void *dest, int value, unsigned int length);
extern int func_07B530(Position *start, Position *end, Actor *object);
extern void func_08DEC0(Pool *pool, Proxy *proxy, Position *start, Position *end, unsigned int flags);
extern unsigned int func_0258B8(int field, int mask);
extern void func_17DE20(Actor *object);
extern int func_071660(void *block, int select, int start, int stop, const char *table);
extern void func_1820C8(Actor *object);
extern void func_182500(Actor *object);
extern void func_082798(void *animation, unsigned char first, unsigned char second);
extern int func_084BE0(Hooks *hooks, int animation);
extern void func_182760(Actor *object);

static __inline__ int relocate(void **slot)
{
    unsigned int offset = (unsigned int)*slot;
    if (offset == 0)
        return 0;
    *slot = D_001F5994 + offset;
    return 1;
}

static __inline__ int relocate_actor(Actor **slot)
{
    unsigned int offset = (unsigned int)*slot;
    Actor *actor;

    if (offset == 0)
        return 0;
    actor = (Actor *)(D_001F5994 + offset);
    if (actor->descriptor != 0) {
        *slot = actor;
        return 1;
    }
    *slot = 0;
    return 0;
}

static __inline__ unsigned int proxy_flags(Actor *object)
{
    Descriptor *descriptor = object->descriptor;
    Entry *entry = &descriptor->entries[object->index];
    unsigned int mask = object->flags & 0x1420;
    unsigned int flags = mask | 0x81;

    if (entry->f0C == 0)
        flags = mask | 1;
    if (entry->f10 != 0)
        flags |= 0x100;
    if (entry->f14 != 0)
        flags |= 0x200;
    if (descriptor->f3F == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags | 0x10;
}

int func_17FDB0(Actor *object)
{
    Proxy *proxy = object->proxy;
    Turret *state = object->state;
    Position start;
    Position end;
    unsigned int flags;
    unsigned int i;

    memset(proxy, 0, 0x34);
    proxy->kind = 2;
    proxy->id = 0xFFFF;
    proxy->owner = object;
    flags = proxy_flags(object);
    if (func_07B530(&start, &end, object)) {
        int pool = 8.0f < end.x - start.x || 8.0f < end.z - start.z;
        proxy->pool = pool;
        func_08DEC0(&D_0021C478[pool], proxy, &start, &end, flags);
    }

    relocate_actor(&state->child);
    if (func_0258B8(0x4C, 0xFF) >= state->required) {
        func_17DE20(state->child);
        object->mode = 5;
        object->flags |= 0x10;
        state->child->flags |= 0x200000;
        return 1;
    }

    for (i = 0; i < 8; ++i)
        state->actors[i] = 0;
    if (!relocate(&state->path) || !relocate(&state->marker) ||
            !relocate_actor(&state->control) || !relocate(&state->region))
        return 0;

    func_071660(&proxy->effect, 0, 0x42, 0x43, D_00211C20);
    object->hooks->update = func_1820C8;
    object->hooks->draw = func_182500;
    func_082798(state->animation, 8, 1);
    func_084BE0(object->hooks, (int)state->animation);
    state->status = 0;
    state->ready = 1;
    func_182760(object);
    return 1;
}
