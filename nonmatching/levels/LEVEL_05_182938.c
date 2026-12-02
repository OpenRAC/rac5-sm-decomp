/* Local USA REL link with gnu-ee-trial-divpad emits 892 of 896 bytes.
 * The first difference is +0x0.
 * Revisit temporary layout around the three normalization calls.
 */
/* Spawns an effect, constructs its basis and resets the per-particle lifetimes. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec3 origin;
    char pad0C[0x44];
    float interval;
    char pad54[4];
    unsigned char bank;
} EffectState;

typedef struct Actor Actor;
typedef struct {
    Vec4 right, up, forward, translation;
    char pad40[5];
    unsigned char state;
    char pad46[0x12];
    EffectState *effect;
    char pad5C[0x14];
    float distance;
} Effect;

typedef struct {
    char pad00[0x3C];
    float lifetime;
    char pad40[8];
} Particle;

extern float sqrtf(float);
extern const Vec3 D_00206D88;
extern Particle D_00383788[][150];
extern Effect *func_1847F8(Actor *owner);

static __inline__ void Copy(Vec3 *out, const Vec3 *from)
{
    out->x = from->x;
    out->y = from->y;
    out->z = from->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(length2 < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(length2);
        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

Effect *func_182938(Actor *owner, const Vec3 *position, const Vec3 *target)
{
    Effect *obj = func_1847F8(owner);
    EffectState *effect = obj->effect;
    Particle *particles;
    unsigned int i;
    float dx, dy, dz;

    Copy(&obj->translation.xyz, position);
    Subtract(&obj->forward.xyz, target, &obj->translation.xyz);
    Normalize(&obj->forward.xyz);
    obj->forward.w = 0.0f;
    Cross(&obj->right.xyz, &D_00206D88, &obj->forward.xyz);
    obj->right.w = 0.0f;
    Normalize(&obj->right.xyz);
    Cross(&obj->up.xyz, &obj->forward.xyz, &obj->right.xyz);

    obj->translation.w = 1.0f;
    obj->right.w = 0.0f;
    obj->up.w = 0.0f;
    obj->forward.w = 0.0f;
    Copy(&effect->origin, &obj->translation.xyz);
    effect->interval = 1.0f / 6.0f;
    particles = D_00383788[effect->bank];
    for (i = 0; i < 150; ++i)
        particles[i].lifetime = 2.0f;

    dx = target->x - position->x;
    dy = target->y - position->y;
    dz = target->z - position->z;
    obj->distance = sqrtf(dx * dx + dy * dy + dz * dz);
    obj->state = 6;
    return obj;
}
