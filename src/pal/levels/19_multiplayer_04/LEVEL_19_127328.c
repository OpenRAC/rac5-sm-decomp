/* RAC5 role
 * Symbol: func_127328
 * Name: Acidbomb_DamageArea
 * Kind: descriptive
 * Subsystem: Moby / Acidbomb
 * Confidence: high
 * Behavior: Damages everything around an acid bomb. It collects up to 32
 *   objects within the given radius, skips the body of the owner and objects
 *   that take no damage, and calls the damage callback of each with the given
 *   damage entry. While the bomb lies as a pool it also throws a splash at a
 *   random point around each object. It reports the result to the owner, adds
 *   a second effect when upgrade 7 of the weapon is active, and with upgrade 8
 *   attaches the seeking acid to objects whose result is 2, with a sound.
 *   Returns nothing.
 * Evidence: LEVEL_16:126168, the update callback of the class Acidbomb,
 *   calls this body when the bomb explodes and once per frame in the pool
 *   state. D_001CEE28 is the damage table with entries scaled by D_001E07B0,
 *   func_015320 reports to the owner and func_128950 is the accepted attach
 *   call. That func_0222A0 asks for an upgrade of weapon 4 is inferred from
 *   its arguments and its use.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x128570
 */

/* LEVEL_19.REL:0x128570 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Actor Actor;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

typedef struct {
    char pad00[0x20];
    Sphere sphere;
    char pad30[4];
} Part;

typedef struct {
    int unk00;
    Part *parts;
    char pad08[0x18];
    int (*damage)(Actor *target, int element, int hit_class, const Vec3 *from, const Vec3 *way, Actor *source, float amount);
} Class;

typedef struct {
    char pad000[0xF8];
    int gadget;
    char pad0FC[0x4A0];
    Actor *body;
} Owner;

typedef struct {
    Owner *owner;
    char pad04[0x44];
    unsigned int level;
} BombState;

struct Actor {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Class *class;
    unsigned char part;
    unsigned char mode;
    char pad46[0x12];
    BombState *state;
};

typedef struct {
    int kind;
    float amount;
    int element;
    int hit_class;
} DamageInfo;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

extern Sound *D_001BE668[];
extern void *D_001BE674;
extern Vec3 D_001CDF48;
extern const DamageInfo D_001CEE28[];
extern const int D_001D1B70[];
extern float D_001E07B0;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern int func_015320(Owner *owner, int kind, Actor *target, int result);
extern unsigned int func_01A758(Actor **out, int max, const Vec3 *position, int a, int b, int c, int d, float radius);
extern int func_0222A0(int category, int upgrade, int gadget);
extern long func_065200(Actor *actor);
extern void func_065418(Actor *actor, int kind, float x, int slot, Owner *owner);
extern void func_073660(Actor *actor, Sound *sound, char **handle, int a, int b, int c, int d, int e, float volume,
                        float pitch, float near, float far);
extern int func_128950(Actor *target, Actor *source, int param);
extern void func_186790(void *emitter, const Vec3 *position, const Vec3 *direction, float a, float b, float c, float d,
                        int color, float e, float f);

static __inline__ const float *Larger(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ float PartSize(const Class *class, int index, float least)
{
    return *Larger(&least, &class->parts[index].sphere.radius);
}

static __inline__ float Random01(void)
{
    return (float)rand() * 4.656613e-10f;
}

static __inline__ float Random(float min, float max)
{
    float range = max - min;

    return min + range * Random01();
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *base, const Vec3 *way, float k)
{
    out->x = base->x + way->x * k;
    out->y = base->y + way->y * k;
    out->z = base->z + way->z * k;
}

static __inline__ float Amount(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
        return info->amount;
    case 1:
    case 2:
        return D_001E07B0 * info->amount;
    default:
        return info->amount;
    }
}

static __inline__ int Damage(Actor *target, int kind, const Vec3 *from, const Vec3 *way, Actor *source)
{
    const DamageInfo *info = &D_001CEE28[kind];
    float amount = Amount(info);

    return target->class->damage(target, info->element, info->hit_class, from, way, source, amount);
}

static __inline__ void Play(Actor *actor, Sound *sound)
{
    if (sound != 0)
        func_073660(actor, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_127328(Actor *actor, int kind, float radius)
{
    Actor *list[32];
    BombState *state = actor->state;
    Owner *owner = state->owner;
    const Vec3 *position = &actor->position;
    unsigned int count;
    unsigned int i;

    count = func_01A758(list, 32, position, 0x129, 0x101, 0x3F, 1, radius);
    if (count == 0)
        return;
    for (i = 0; i < count; i++) {
        Actor *target = list[i];
        Vec3 way;
        int upgraded;
        int result;

        if (owner->body == target)
            continue;
        Subtract(&way, &target->position, position);
        if (target->class->damage == 0)
            continue;
        upgraded = state->level >= 2;
        if (actor->mode == 1) {
            Vec3 side;
            Vec3 point;
            float angle = Random01() * 2.0f * 3.1415927f;
            float size;
            float width;

            side.x = cosf(angle);
            side.z = sinf(angle);
            side.y = 0.2f;
            size = PartSize(target->class, target->part, 0.5f);
            size = Random(size * 0.5f, size);
            AddScaled(&point, &target->position, &side, size);
            width = Random((0.050000004f * STEP), 0.24000001f);
            func_186790(D_001BE674, &point, &D_001CDF48, 0.012f, width, 0.2f, 12.500249f, D_001D1B70[upgraded],
                        (5.0000997f / STEP), 0.0f);
        }
        result = Damage(target, kind, position, &way, actor);
        func_015320(state->owner, 4, target, result);
        if (func_0222A0(4, 7, owner->gadget) && func_065200(target) && result != 0)
            func_065418(target, 17, (90.00179f / STEP), 4, state->owner);
        if (actor->mode == 1 && func_0222A0(4, 8, owner->gadget) && result == 2) {
            if (func_128950(target, actor, D_001D1B70[upgraded]))
                Play(actor, D_001BE668[2]);
        }
    }
}
