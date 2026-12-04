/* USA LEVEL_24:0x171E58. Spawns an oriented effect and seeds the
 * per-instance vectors and angular rate.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Vec4;
typedef struct { Vec4 right, up, forward, position; } Basis;
typedef struct {
    unsigned int effect;
    Vec3 drift, random_direction, velocity;
    float spin;
} State;
typedef struct {
    Basis basis;
    char pad40[0x18];
    State *state;
} Actor;
typedef struct { char pad00[0x24]; unsigned int key; char pad28[0x1c]; } Entry;
typedef struct { char pad00[0x34]; Entry *entries; unsigned int count; } Table;

extern Table *D_001D7A10;
extern Actor *func_076C50(Entry *, unsigned int, void *, int);
extern int rand(void);
extern float cosf(float);

static __inline__ void Cross(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

Actor *func_171E58(const Basis *frame, unsigned int effect,
                   const Vec3 *position, const Vec3 *direction, float speed)
{
    unsigned int index;
    Entry *entry = D_001D7A10->entries;
    Actor *actor;
    Vec3 *r, *f;
    State *state;
    float length2, inverse, angle, x, y, planar, spin;

    for (index = 0; index < D_001D7A10->count; ++index, ++entry)
        if (entry->key == 0xb32180a3u)
            break;
    if (index >= D_001D7A10->count)
        return 0;
    actor = func_076C50(entry, 0xb32180a3u, 0, 255);
    if (!actor)
        return 0;

    f = &actor->basis.forward.xyz;
    r = &actor->basis.right.xyz;
    f->x = direction->x;
    f->y = direction->y;
    f->z = direction->z;
    actor->basis.forward.w = 0.0f;
    Cross(r, &frame->up.xyz, f);
    actor->basis.right.w = 0.0f;
    length2 = r->x * r->x + r->y * r->y + r->z * r->z;
    if (!(length2 < 2.3841858e-7f)) {
        inverse = 1.0f / __builtin_sqrtf(length2);
        r->x *= inverse;
        r->z *= inverse;
        r->y *= inverse;
    }
    Cross(&actor->basis.up.xyz, f, r);
    actor->basis.up.w = 0.0f;
    actor->basis.position.xyz.x = position->x;
    actor->basis.position.xyz.y = position->y;
    actor->basis.position.xyz.z = position->z;
    actor->basis.right.w = 0.0f;
    actor->basis.up.w = 0.0f;
    actor->basis.forward.w = 0.0f;
    actor->basis.position.w = 1.0f;

    state = actor->state;
    spin = ((float)rand() * 0x1p-31f) * 0.104719765f + 0.104719765f;
    state->effect = effect;
    state->spin = spin;
    state->velocity.x = speed * direction->x;
    state->velocity.y = speed * direction->y;
    state->velocity.z = speed * direction->z;
    state->drift.x = frame->up.xyz.x * -0.011111112f;
    state->drift.y = frame->up.xyz.y * -0.011111112f;
    state->drift.z = frame->up.xyz.z * -0.011111112f;
    state->random_direction.z = (float)rand() * 0x1p-30f - 1.0f;
    angle = (float)rand() * 2.925836239e-9f - 3.141592741f;
    x = cosf(angle);
    y = __builtin_sqrtf(1.0f - x * x);
    if (angle < 0.0f)
        y = -y;
    planar = __builtin_sqrtf(1.0f - state->random_direction.z * state->random_direction.z);
    state->random_direction.x = x * planar;
    state->random_direction.y = y * planar;
    return actor;
}

/* Local comparison with gnu-ee-trial-divpad.
 * LEVEL_24 1056/1096 bytes, 263 differing words, first at +0xC.
 * Reopening condition
 * Check the setup calls following both spawn branches and recover the joint-
 * offset and scaled-direction lifetimes.
 */
