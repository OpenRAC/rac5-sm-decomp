/* RAC5 role
 * Symbol: func_15D410
 * Name: damageNearby__ElectroshockWave
 * Kind: descriptive
 * Subsystem: ElectroshockWave / Damage
 * Confidence: high
 * Behavior: Damages the actors around a shock wave. It collects up to 16
 *   actors within the given radius and calls the hit callback of each one that
 *   has one, with the unit direction from the wave to the actor. The damage
 *   entry is 0xF5 for wave 0 and 0xFE for wave 1; an entry of mode 2 gives
 *   half of its amount. The point half a vector below the position is computed
 *   but not used.
 * Evidence: Called twice by the update callback of ElectroshockWave
 *   (LEVEL_01:0x16BC48) with the radii 4.75 and 3.5. The damage entries are 16
 *   bytes each in the table D_001EBED8, read the same way by LEVEL_01:0x16B678
 *   of ElectroBall. The callback is at 0x20 of the class of the actor.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x15D410; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x15D410 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int mode;
    float amount;
    int kind;
    int element;
} Damage;

typedef struct Actor Actor;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Actor *actor, int kind, int element, Vec3 *position, Vec3 *direction, Actor *source, float amount);
} ActorClass;

struct Actor {
    char pad_00[0x10];
    Vec3 up;
    char pad_1C[0x14];
    Vec3 position;
    char pad_3C[4];
    ActorClass *info;
};

extern Damage D_001EBED8[];

extern float sqrtf(float x);
extern unsigned int func_01AEF8(Actor **actors, int limit, Vec3 *center, float radius, int mask, int flags, int groups, int column);

static __inline__ void AddScaled3(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(squared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ float DamageAmount(const Damage *damage)
{
    switch (damage->mode) {
    case 0:
    case 1:
        return damage->amount;
    case 2:
        return damage->amount * 0.5f;
    default:
        return damage->amount;
    }
}

static __inline__ int Hit(Actor *actor, int index, Vec3 *position, Vec3 *direction, Actor *source)
{
    ActorClass *info = actor->info;
    Damage *damage;

    if (info->hit == 0)
        return -1;
    damage = &D_001EBED8[index];
    return info->hit(actor, damage->kind, damage->element, position, direction, source, DamageAmount(damage));
}

void func_15D410(Actor *actor, int wave, float radius)
{
    Actor *actors[16];
    Vec3 base;
    Vec3 direction;
    unsigned int count;
    unsigned int i;

    count = func_01AEF8(actors, 16, &actor->position, radius, 0x469, 1, 0x36, 1);
    AddScaled3(&base, &actor->position, &actor->up, -0.5f);
    for (i = 0; i < count; i++) {
        Actor *target = actors[i];

        if (target != 0 && target->info != 0 && target->info->hit != 0) {
            Sub3(&direction, &target->position, &actor->position);
            Normalize(&direction);
            if (wave == 0)
                Hit(target, 0xF5, &actor->position, &direction, actor);
            else if (wave == 1)
                Hit(target, 0xFE, &actor->position, &direction, actor);
        }
    }
}
