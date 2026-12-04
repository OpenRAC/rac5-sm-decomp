/*
 * USA LEVEL_01.REL 0x1557C0 through 0x155984 (exclusive).
 * Pinned -O2 -G0 isolated link: 456 of 452 bytes by size,
 * 56 differing words, first differing word at +0x18.
 * Trace descriptor dispatch, then mirror the control flow of accepted
 * neighboring 155B90 for the pool flags and registration.
 */
/* Initializes an actor's segment record and registers it with its bounds pool. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char unused[0x0c];
    int kind_a;
    int kind_b;
    int kind_c;
    unsigned char rest[0x1c];
} Entry;

typedef struct {
    unsigned char unused[4];
    Entry *entries;
    unsigned char rest[0x37];
    unsigned char kind;
} Table;

typedef struct {
    unsigned char unused[0x30];
    Vec3 position;
    unsigned char gap_3c[4];
    Table *table;
    unsigned char index;
    unsigned char gap_45[0x1f];
    unsigned int flags;
} Owner;

typedef struct {
    unsigned short handle;
    unsigned char mode;
    unsigned char active_pool;
    Owner *owner;
    Vec3 first;
    Vec3 second;
    unsigned char pool;
    unsigned char unused;
    unsigned short flags;
} State;

typedef struct {
    unsigned char unused[0x34];
    float y;
    unsigned char gap_38[0x0d];
    unsigned char mode;
    unsigned char gap_46[0x12];
    State *state;
    int key;
    unsigned char gap_60[4];
    unsigned int flags;
    unsigned char gap_68[8];
    float timer;
} Actor;

typedef struct {
    unsigned char storage[0x68];
} Pool;

extern Pool D_0022F6F8[];
extern void func_095270(Pool *, State *, Vec3 *, Vec3 *, unsigned int);

static __inline__ void add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ unsigned int bounds_flags(Owner *owner)
{
    Table *table = owner->table;
    Entry *entry = &table->entries[owner->index];
    unsigned int flags = owner->flags;
    unsigned int base = flags & 0x1420;
    unsigned int bits = base | 0x81;

    if (entry->kind_a == 0)
        bits = base | 1;
    if (entry->kind_b)
        bits |= 0x100;
    if (entry->kind_c)
        bits |= 0x200;
    if (table->kind == 1)
        bits |= 0x800;
    if ((flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

extern int D_0020740C;
extern int func_12A068(unsigned int);
extern int func_0286F0(int);
extern void func_0133E8(State *, Actor *, int, int);

int func_1557C0(Actor *actor)
{
    State *state;
    Owner *owner;
    Vec3 first, second;
    unsigned int flags;

    actor->flags |= 0x1000;
    if (D_0020740C == 0)
        D_0020740C = func_12A068(0x49209707);
    if (func_0286F0(actor->key)) {
        actor->mode = 2;
        actor->y += -0.25f;
    } else {
        actor->timer = 10.000199317932129f;
        actor->y += 0.25f;
    }

    state = actor->state;
    func_0133E8(state, actor, 1, 0);
    owner = state->owner;
    add(&first, &state->first, &owner->position);
    add(&second, &state->second, &owner->position);
    flags = bounds_flags(owner);
    state->active_pool = state->pool;
    func_095270(&D_0022F6F8[state->pool], state, &first, &second, flags | state->flags);
    return 1;
}
