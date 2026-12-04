/* LEVEL_01.REL:0x16FB98. Spawn an object and populate its initial state. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Transform;

typedef struct {
    Transform transform;
    char pad40[5];
    unsigned char mode;
    char pad46[0x12];
    void *state;
    char pad5c[8];
    unsigned int flags;
    unsigned int handle;
    char pad6c[4];
    float timer;
} Obj;

typedef struct {
    unsigned int source;
    Vec3 origin;
    Vec3 vector10;
    int handle;
    char pad20[0x10];
    Vec3 vector30;
    unsigned int value3c, value40;
    char pad44[8];
    float value4c, value50;
    int value54;
    char pad58[4];
    unsigned int variant;
    float value60;
    char pad64[0x38];
    unsigned char status[3];
} SpawnState;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1c];
} ClassEntry;

typedef struct {
    char pad00[0x34];
    ClassEntry *entries;
    unsigned int count;
} ClassList;

extern ClassList *D_00206D90;

static __inline__ ClassEntry *FindClass(unsigned int id)
{
    ClassList *list = D_00206D90;
    unsigned int i;

    for (i = 0; i < list->count; ++i) {
        ClassEntry *entry = &list->entries[i];
        if (entry->id == id)
            return entry;
    }
    return 0;
}


extern Obj *func_07C558(ClassEntry *entry, unsigned int id, const Transform *transform, int mode);
extern void func_171C70(Obj *obj, float scale);
extern float sqrtf(float x);
extern Vec3 D_00217E78;
extern Vec3 D_00217E88;

static inline Vec3 Cross(const Vec3 *a, const Vec3 *b)
{
    Vec3 result;

    result.x = a->y * b->z - a->z * b->y;
    result.y = a->z * b->x - a->x * b->z;
    result.z = a->x * b->y - a->y * b->x;
    return result;
}

static inline void Normalize(Vec3 *v)
{
    float length_squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length_squared < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(length_squared);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

Obj *func_16FB98(Obj *parent, unsigned int value40, const Vec4 *position,
                 const Vec3 *direction, unsigned int value3c, unsigned int variant)
{
    Transform transform;
    Vec3 origin;
    Vec3 spawn_position = position->v;
    SpawnState *state;
    ClassEntry *entry;
    Obj *spawned;
    Vec3 direction_copy = *direction;
    unsigned int source = *(unsigned int *)parent->state;
    const float scale = 0.1f;
    unsigned int id = variant < 3 ? 0xB932F1EFu : 0x7E9CC249u;

    transform.right.v = Cross(&D_00217E88, &direction_copy);
    transform.up.v = Cross(&direction_copy, &transform.right.v);
    transform.forward.v = direction_copy;
    transform.position.v = spawn_position;
    transform.position.w = 1.0f;
    transform.right.w = 0.0f;
    transform.up.w = 0.0f;
    transform.forward.w = 0.0f;

    entry = FindClass(0xB932F1EFu);
    if (entry == 0)
        return 0;
    spawned = func_07C558(entry, id, &transform, 0xff);
    if (spawned == 0)
        return 0;

    origin.x = parent->transform.forward.v.x * 3.0f + parent->transform.position.v.x;
    origin.y = parent->transform.forward.v.y * 3.0f + parent->transform.position.v.y;
    origin.z = parent->transform.forward.v.z * 3.0f + parent->transform.position.v.z;
    spawned->transform.position.v.x = spawn_position.x;
    spawned->transform.position.v.y = (spawn_position.y + 0.25f) - 0.080000006f;
    spawned->transform.position.v.z = spawn_position.z;
    spawned->transform.forward.v = direction_copy;
    Normalize(&spawned->transform.forward.v);
    spawned->transform.right.v = Cross(&D_00217E88, &spawned->transform.forward.v);
    spawned->transform.right.w = 0.0f;
    Normalize(&spawned->transform.right.v);
    spawned->transform.up.v = Cross(&spawned->transform.forward.v, &spawned->transform.right.v);
    spawned->transform.up.w = 0.0f;
    func_171C70(spawned, scale);

    state = spawned->state;
    state->source = source;
    state->origin = origin;
    state->vector30 = D_00217E78;
    state->vector10 = D_00217E78;
    state->handle = -1;
    state->value40 = value40;
    state->value3c = value3c;
    state->variant = variant;
    state->value60 = scale;
    state->value50 = 0.3f;
    state->value4c = 255.0f;
    state->value54 = 0;
    state->status[0] = 0;
    state->status[2] = 0;
    state->status[1] = 0;
    spawned->timer = 0.0f;
    spawned->mode = 0;
    spawned->handle = 0xffffffffu;
    spawned->flags |= 0x4400;
    return spawned;
}

/* Isolated link at LEVEL_01.REL 0x16FB98 with pinned / gnu-ee-trial:
 * 1584 of 1388 bytes, 394 differing words, first at +0x0.
 * Revisit the scalar vector-store and stack layout around spawn, and keep the
 * LEVEL_16 variant threshold independent when comparing placement families.
 */
