/*
 * USA LEVEL_01.REL 0x15B738 through 0x15BA58 (exclusive).
 * Pinned -O2 -G0 isolated link: 740 of 800 bytes by size,
 * 198 differing words, first differing word at +0x0.
 * Reconcile the accepted 0300D8 return contract and determine the provenance
 * of the pre-call position copy before trying to match the update path.
 */
/* Updates the active state's lifetime, collision proxy and transition. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct Actor Actor;
typedef struct Volume Volume;
typedef struct Configuration Configuration;

typedef struct {
    unsigned char bytes[0x68];
} Pool;

typedef struct {
    unsigned char unused[0x2c];
    Volume *entry;
    unsigned char gap_30[0x18];
    Volume *exit;
} Collision;

typedef struct {
    unsigned char unused[0xc];
    unsigned int field_0c, field_10, field_14;
    unsigned char gap_18[0x1c];
} Record;

typedef struct {
    unsigned char unused[4];
    Record *records;
    unsigned char gap_08[0x37];
    unsigned char field_3f;
} RecordTable;

typedef struct {
    unsigned short index;
    unsigned char unused;
    unsigned char registered_pool;
    Actor *bounds_owner;
    Vec3 lower, upper;
    unsigned char pool;
    unsigned char gap_41;
    unsigned short bounds_flags;
} Proxy;

typedef struct {
    unsigned char unused[0x20];
    Proxy proxy;
    unsigned char gap_44[0x1c];
    int lifetime;
    unsigned char gap_64[0x1a];
    unsigned char sound_pending;
} State;

struct Actor {
    unsigned char unused[0x30];
    Vec4 position;
    RecordTable *table;
    unsigned char table_index;
    unsigned char state_id;
    unsigned char gap_46[0xe];
    Collision *collision;
    State *state;
    unsigned char gap_5c[8];
    unsigned int flags;
};

extern float D_0020D840;
extern Configuration D_0021E9C8;
extern Pool D_0022F6F8[];
extern void func_15D3D0(Vec4 *);
extern int func_084708(Volume *, Vec3 *);
extern void func_01A2A0(Vec4 *);
extern int func_0300D8(float, Collision *, Actor *, Configuration *, unsigned long);
extern void func_095858(Pool *, unsigned int);
extern void func_095270(Pool *, Proxy *, Vec3 *, Vec3 *, unsigned int);
extern void func_15C260(Actor *, int, int);
extern void func_07CD28(Actor *, unsigned int, float, int, int, float);

static __inline__ int overlaps(Actor *actor)
{
    Collision *collision = actor->collision;
    Vec4 probe, origin;
    Vec3 delta;

    if (!collision->entry)
        return 0;
    func_15D3D0(&probe);
    if (!func_084708(collision->entry, &probe.xyz) ||
        (collision->exit && func_084708(collision->exit, &probe.xyz)))
        return 0;
    func_01A2A0(&origin);
    delta.x = origin.xyz.x - actor->position.xyz.x;
    delta.y = origin.xyz.y - actor->position.xyz.y;
    delta.z = origin.xyz.z - actor->position.xyz.z;
    return delta.x * delta.x + delta.y * delta.y + delta.z * delta.z <= 625.0f;
}

void func_15B738(Actor *actor)
{
    State *state = actor->state;
    Collision *collision = actor->collision;
    Actor *bounds_owner;
    Record *record;
    Vec3 lower, upper;
    unsigned int flags;
    unsigned char pool;
    int update;

    state->lifetime = (int)((unsigned int)state->lifetime - 1);
    if (overlaps(actor)) {
        func_15C260(actor, actor->state_id, 5);
        return;
    }
    if (state->lifetime > 0) {
        update = func_0300D8(D_0020D840, collision, actor, &D_0021E9C8, 0);
        bounds_owner = state->proxy.bounds_owner;
        lower.x = state->proxy.lower.x + bounds_owner->position.xyz.x;
        lower.y = state->proxy.lower.y + bounds_owner->position.xyz.y;
        lower.z = state->proxy.lower.z + bounds_owner->position.xyz.z;
        upper.x = state->proxy.upper.x + bounds_owner->position.xyz.x;
        upper.y = state->proxy.upper.y + bounds_owner->position.xyz.y;
        upper.z = state->proxy.upper.z + bounds_owner->position.xyz.z;
        record = &bounds_owner->table->records[bounds_owner->table_index];
        flags = (bounds_owner->flags & 0x1420) | 1;
        if (record->field_0c)
            flags |= 0x80;
        if (record->field_10)
            flags |= 0x100;
        if (record->field_14)
            flags |= 0x200;
        if (bounds_owner->table->field_3f == 1)
            flags |= 0x800;
        if (bounds_owner->flags & 8)
            flags |= 0x400;
        flags |= state->proxy.bounds_flags;
        pool = state->proxy.pool;
        if (state->proxy.index != 0xffff) {
            func_095858(&D_0022F6F8[state->proxy.registered_pool], state->proxy.index);
            state->proxy.index = 0xffff;
        }
        state->proxy.registered_pool = pool;
        func_095270(&D_0022F6F8[pool], &state->proxy, &lower, &upper, flags);
        if (update == 1) {
            if (state->sound_pending) {
                state->sound_pending = 0;
                func_07CD28(actor, 0x12, 0.15f, 0, 1, 0.0f);
            }
            return;
        }
    }
    func_15C260(actor, actor->state_id, 4);
}
