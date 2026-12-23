/* RAC5 role
 * Symbol: func_1AE190
 * Name: HitObjectsAroundPoint
 * Kind: descriptive
 * Subsystem: Combat / Area damage
 * Confidence: high
 * Behavior: Hits every object in a sphere around a point. Each object with a
 *   damage callback gets the kind and element of attack record 0xFC, a unit
 *   direction from the object to the center, the hero's body as the source and
 *   the record's amount, which is halved for records of mode 2. Objects that
 *   react and pass a state test also receive the effect of attack record 0xFD.
 * Evidence: func_01CD48 collects up to 32 objects in the sphere, D_0022DCD8
 *   is the attack damage table, func_07AA10 tests the state of an object and
 *   func_07AC28 applies an attack record. The name of the weapon behind the
 *   two records is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1AE190; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1AE190 */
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
    char pad00[0x20];
    int (*hit)(Actor *actor, int kind, int element, Vec3 *position, Vec3 *direction, Actor *source, float amount);
} ActorClass;

struct Actor {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    ActorClass *info;
};

typedef struct {
    char pad000[0x59C];
    Actor *body;
} Hero;

extern Damage D_0022DCD8[];
extern Hero D_0024C650;

extern float sqrtf(float x);
extern unsigned int func_01CD48(Actor **actors, int limit, Vec3 *center, float radius, int mask, int flags, int groups, int column);
extern long func_07AA10(Actor *actor);
extern void func_07AC28(Actor *actor, int attack, int event, int link, float value);

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline float DamageAmount(const Damage *damage)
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

static inline int Hit(Actor *actor, int index, Vec3 *position, Vec3 *direction, Actor *source)
{
    ActorClass *info = actor->info;
    Damage *damage;

    if (info->hit == 0)
        return -1;
    damage = &D_0022DCD8[index];
    return info->hit(actor, damage->kind, damage->element, position, direction, source, DamageAmount(damage));
}

void func_1AE190(Vec3 *center, float radius)
{
    Actor *actors[32];
    unsigned int count;
    unsigned int i;

    count = func_01CD48(actors, 32, center, radius, 0x129, 0x101, 6, 1);
    for (i = 0; i < count; i++) {
        Actor *actor = actors[i];
        Vec3 direction;
        int result;

        if (actor->info != 0 && actor->info->hit != 0) {
            Subtract(&direction, center, &actor->position);
            Normalize(&direction);
            result = Hit(actor, 0xFC, &actor->position, &direction, D_0024C650.body);
            if (func_07AA10(actor) && result)
                func_07AC28(actor, 0xFD, 0, 0, 0.0f);
        }
    }
}
