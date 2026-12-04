/*
 * USA LEVEL_01.REL 0x155990 through 0x155B8C (exclusive).
 * Pinned -O2 -G0 isolated link: 508 of 508 bytes by size,
 * 43 differing words, first differing word at +0xC.
 * Trace the descriptor dispatch and compare the first timer and conditional-
 * store block with accepted 155B90.
 */
/* Updates the bounds pool while the actor is in its timed lowering state. */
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

extern void func_095858(Pool *, unsigned int);

void func_155990(Actor *actor)
{
    if (actor->mode == 2 && actor->timer != 0.0f) {
        State *state = actor->state;
        Owner *owner;
        Vec3 first, second;
        unsigned int flags;
        unsigned char pool;
        Pool *previous;

        actor->y -= 0.04999900236725807f;
        owner = state->owner;
        add(&first, &state->first, &owner->position);
        add(&second, &state->second, &owner->position);
        flags = bounds_flags(owner) | state->flags;
        pool = state->pool;
        previous = &D_0022F6F8[state->active_pool];
        if (state->handle != 0xffff) {
            func_095858(previous, state->handle);
            state->handle = 0xffff;
        }
        state->active_pool = pool;
        func_095270(&D_0022F6F8[pool], state, &first, &second, flags);
        actor->timer -= 1.0f;
        if (actor->timer < 0.0f)
            actor->timer = 0.0f;
    }
}
