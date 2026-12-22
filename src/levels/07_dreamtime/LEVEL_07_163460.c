/* RAC5 role
 * Symbol: func_163460
 * Name: DamageTargetsOnPath
 * Kind: descriptive
 * Subsystem: Weapons / Projectile damage
 * Confidence: medium
 * Behavior: Takes a radius of 0.117 times the length of the projectile,
 *   collects up to sixteen actors around the point at that distance along the
 *   path and again around the point at 0.55 of the length, and calls the
 *   damage handler of each with the attack record 244, the position of the
 *   target and the unit direction from the projectile to it. An attack of kind
 *   2 does half damage.
 * Evidence: func_01CAA8 returns the actors inside a sphere, the handler at
 *   offset 0x20 of the class receives damage, element and hit class from the
 *   attack damage table D_0022DA58, and the direction is normalized with
 *   sqrtf. Which weapon owns attack record 244 is unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x163460; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x163460 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

typedef struct Actor Actor;

typedef struct {
    unsigned char pad_00[0x20];
    void (*damage)(Actor *actor, float damage, int element, int hit_class, const Vec4 *point, const Vec4 *direction, Actor *source);
} ActorClass;

typedef struct {
    int field_00;
    float length;
} Projectile;

struct Actor {
    unsigned char pad_00[0x10];
    Vec4 direction;
    unsigned char pad_20[0x10];
    Vec4 position;
    ActorClass *actor_class;
    unsigned char pad_44[0x14];
    Projectile *data;
};

extern DamageInfo D_0022DA58[];

extern float sqrtf(float x);
extern unsigned int func_01CAA8(Actor **out, int capacity, const Vec4 *center, int type_mask, int hit_mask, int flags, int unique, float radius);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Normalize(Vec4 *v)
{
    float length_sq = Dot(v, v);
    float inverse;

    if (length_sq < 2.3841857910156e-07f)
        return;
    inverse = 1.0f / Sqrt(length_sq);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static inline float DamageOf(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->damage;
    case 2:
        return info->damage * 0.5f;
    default:
        return info->damage;
    }
}

static inline void Damage(Actor *target, int index, const Vec4 *point, const Vec4 *direction, Actor *source)
{
    const DamageInfo *info;

    if (target->actor_class->damage == 0)
        return;
    info = &D_0022DA58[index];
    target->actor_class->damage(target, DamageOf(info), info->element, info->hit_class, point, direction, source);
}

void func_163460(Actor *actor)
{
    Actor *targets[16];
    Projectile *data = actor->data;
    float radius = data->length * 0.117f + 0.0f;
    float distance;

    {
        Vec4 center;
        unsigned int count;
        unsigned int i;

        AddScaled(&center, &actor->position, &actor->direction, radius);
        count = func_01CAA8(targets, 16, &center, 0x129, 0x101, 0x36, 1, radius);
        for (i = 0; i < count; i++) {
            Actor *target = targets[i];

            if (target->actor_class->damage != 0) {
                Vec4 point;
                Vec4 direction;

                Copy(&point, &target->position);
                Sub(&direction, &point, &actor->position);
                Normalize(&direction);
                Damage(target, 244, &point, &direction, actor);
            }
        }
    }
    {
        Vec4 center;
        unsigned int count;
        unsigned int i;

        distance = data->length * 0.55f + 0.0f;
        AddScaled(&center, &actor->position, &actor->direction, distance);
        count = func_01CAA8(targets, 16, &center, 0x129, 0x101, 0x36, 1, radius);
        for (i = 0; i < count; i++) {
            Actor *target = targets[i];

            if (target->actor_class->damage != 0) {
                Vec4 point;
                Vec4 direction;

                Copy(&point, &target->position);
                Sub(&direction, &point, &actor->position);
                Normalize(&direction);
                Damage(target, 244, &point, &direction, actor);
            }
        }
    }
}
