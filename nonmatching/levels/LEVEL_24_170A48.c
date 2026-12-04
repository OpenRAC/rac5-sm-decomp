/* USA LEVEL_24:0x170A48. Spawns and initializes the main actor and its
 * companion from two class-table entries.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { char pad00[0x24]; unsigned int key; char pad28[0x1c]; } Entry;
typedef struct { char pad00[0x34]; Entry *entries; unsigned int count; } Table;
typedef struct Actor Actor;
typedef struct {
    char pad00[0xf8];
    int gadget_level;
} Rider;
typedef struct {
    Rider *rider;
    int index;
    Actor *owner;
    Actor *companion;
    float limit, magnitude;
    int upgrade, count;
    char pad20[0xc];
    float delay;
} State;
struct Actor {
    char pad00[0x10];
    Vec3 up;
    char pad1c[4];
    Vec3 forward;
    char pad2c[4];
    Vec3 position;
    char pad3c[9];
    unsigned char mode, active;
    char pad47[0x11];
    State *state;
    char pad5c[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern Table *D_001D7A10;
extern int rand(void);
extern Actor *func_076C50(Entry *, unsigned int, void *, int);
extern int func_022400(int, int);
extern void func_171938(Actor *);
extern void func_173038(char *, int);

static __inline__ Entry *Find(unsigned int key)
{
    unsigned int index;
    Entry *e = D_001D7A10->entries;
    for (index = 0; index < D_001D7A10->count; ++index, ++e)
        if (e->key == key)
            return e;
    return 0;
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(length2 < 2.3841858e-7f)) {
        float scale = length / __builtin_sqrtf(length2);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

Actor *func_170A48(Actor *owner, void *transform)
{
    Entry *entry = Find(0x9fa3a84fu);
    Actor *actor = entry ? func_076C50(entry, 0x9fa3a84fu, transform, 255) : 0;
    State *state;

    if (!actor)
        return 0;
    actor->position.x += actor->up.x * 0.7f;
    actor->position.y += actor->up.y * 0.7f;
    actor->position.z += actor->up.z * 0.7f;
    state = actor->state;
    state->rider = owner->state->rider;
    state->upgrade = *(int *)(func_022400(14, state->rider->gadget_level) + 0x3c);
    actor->active = 1;
    actor->timer = 1800.0f;
    actor->mode = 0;
    actor->flags |= 0x20u;

    entry = Find(0x69657ff4u);
    state->companion = entry ? func_076C50(entry, 0x07a73699u, transform, 255) : 0;
    state->magnitude = 0.1f;
    SetLength(&actor->forward, 0.1f);
    SetLength(&state->companion->up, state->magnitude);
    state->owner = owner;
    state->index = 0;
    state->limit = 10.0f;
    state->count = 10;
    state->delay = ((float)rand() * 0x1p-31f) * 13.0f + 12.0f;
    func_171938(actor);
    func_173038((char *)owner, (int)actor);
    return actor;
}

/* Local comparison with gnu-ee-trial-divpad.
 * LEVEL_24 872/924 bytes, 227 differing words, first at +0x8.
 * Reopening condition
 * Recover the common spawn-condition tree and the first position update live
 * ranges using the accepted class lookup.
 */
