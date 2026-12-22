/* RAC5 role
 * Symbol: func_17CBF8
 * Name: HitFirstActorBehindTorsoShot
 * Kind: descriptive
 * Subsystem: TorsoAShot / Damage
 * Confidence: high
 * Behavior: Traces from a point to the middle of the torso shot (its
 *   position plus half of its direction) and damages the first traced actor
 *   whose class has a hit callback, with the damage of the current level taken
 *   from a tuning table; the result is the result of that callback. Returns -1
 *   when the shot is not active. Without a hit it returns 4 while the time is
 *   not above the limit and -1 afterwards.
 * Evidence: Called by LEVEL_16:0x17C740, the update callback of TorsoAShot,
 *   with the old position as the start point. func_01AC50 collects traced
 *   actors (at most 10) and the class callback at 0x20 is the hit callback.
 *   The return value is used as a target count, so the names of the two
 *   results are not certain.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x17CBF8; one complete USA placement
 */

/* LEVEL_16.REL:0x17CBF8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float speed[4];
    float damage[4];
} Tuning;

typedef struct Torso Torso;
typedef struct Actor Actor;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Actor *actor, int kind, int count, Vec3 *position, Vec3 *direction, Torso *source, float damage);
} ActorClass;

struct Actor {
    char pad_00[0x40];
    ActorClass *info;
};

typedef struct {
    int state;
    int active;
    int at_08;
    float time;
    float limit;
} TorsoData;

struct Torso {
    char pad_00[0x20];
    Vec3 direction;
    int at_2C;
    Vec3 position;
    char pad_3C[0x18];
    TorsoData *data;
};

extern const Vec3 D_001CCD48;
extern int D_001D04A0;
extern Tuning D_001CECD0[];

extern void *memset(void *d, int value, unsigned int size);
extern float sqrtf(float x);
extern unsigned int func_01AC50(Actor **actors, int limit, Vec3 *from, Vec3 *direction, float length, int mask, int flags, int groups, int column);

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void AddScaled3(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ float Unit(Vec3 *d, const Vec3 *a, float squared)
{
    float length = sqrtf(squared);
    float inverse = 1.0f / length;

    d->x = inverse * a->x;
    d->y = inverse * a->y;
    d->z = inverse * a->z;
    return length;
}

static __inline__ float Normalize(Vec3 *d, const Vec3 *a, const Vec3 *fallback)
{
    float length = a->x * a->x + a->y * a->y + a->z * a->z;

    if (length < 2.384185791015625e-7f) {
        Copy3(d, fallback);
        length = 0.0f;
    } else {
        length = Unit(d, a, length);
    }
    return length;
}

static __inline__ float TuningDamage(int level, int column)
{
    return D_001CECD0[level].damage[column];
}

static __inline__ unsigned int TraceBetween(Actor **actors, int limit, Vec3 *from, const Vec3 *to)
{
    Vec3 step;
    Vec3 direction;
    float length;

    Sub3(&step, to, from);
    length = Normalize(&direction, &step, &D_001CCD48);
    return func_01AC50(actors, limit, from, &direction, length, 0x129, 0x101, 0x3E, 1);
}

int func_17CBF8(Torso *torso, Vec3 *from)
{
    TorsoData *data = torso->data;
    Vec3 middle;
    Actor *actors[10];
    unsigned int count;
    unsigned int i;

    if (data->active == 0)
        return -1;
    AddScaled3(&middle, &torso->position, &torso->direction, 0.5f);
    memset(actors, 0, sizeof(actors));
    count = TraceBetween(actors, 10, from, &middle);
    for (i = 0; i < count; i++) {
        if (actors[i] != 0 && actors[i]->info->hit != 0)
            return actors[i]->info->hit(actors[i], 1, 1, &torso->position, &torso->direction, torso, TuningDamage(D_001D04A0 - 16, 1));
    }
    if (data->limit >= data->time)
        return 4;
    return -1;
}
