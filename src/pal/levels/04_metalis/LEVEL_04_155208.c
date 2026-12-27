/* RAC5 role
 * Symbol: func_155208
 * Name: UpdateBlasterShot
 * Kind: descriptive
 * Subsystem: Weapons / Blaster
 * Confidence: high
 * Behavior: Updates one blaster shot. It adds one to the age and removes the
 *   shot after the life time of its owner. Otherwise it moves the shot by its
 *   velocity, and when the path meets a surface or another object it stops the
 *   shot at 0.85 of the distance to the contact, damages the object it met
 *   through its class callback, may create a linked object at weapon level 3,
 *   marks the shot as finished and plays the impact sound D_00220954. At the
 *   end it draws the trail from the old position.
 * Evidence: The body is the update callback of the class BlasterShot;
 *   func_021B80 is the path test, the table D_002326D8 holds amount, element
 *   and hit class for each level, func_015C80 credits the result to the owner
 *   and func_157798 emits trail particles. The name of the created object is
 *   not known.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x156508
 */

/* LEVEL_04.REL:0x156508 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Actor Actor;
typedef struct Object Object;

typedef struct {
    int kind;
    float amount;
    int element;
    int hit_class;
} DamageInfo;

typedef struct {
    char pad00[0x20];
    int (*damage)(Actor *actor, float amount, int element, int hit_class, const Vec4 *point, const Vec3 *direction, Object *source);
} ActorClass;

struct Actor {
    char pad00[0x40];
    ActorClass *actor_class;
};

typedef struct {
    char pad000[0xF8];
    int team;
    char pad0FC[0x59C - 0xFC];
    Actor *actor;
    char pad5A0[0x9E4 - 0x5A0];
    float shot_life;
} Player;

typedef struct {
    Player *owner;
    int level;
    int field_08;
    Actor *target;
    Vec4 velocity;
    char pad20[0x9C - 0x20];
    float length;
    int field_A0;
    unsigned int flags;
} Shot;

struct Object {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x58 - 0x40];
    Shot *shot;
    char pad5C[0x70 - 0x5C];
    float age;
};

typedef struct {
    Vec3 normal;
    short part;
    short flags;
    Actor *actor;
    int kind;
} Hit;

typedef union {
    Vec3 direction;
    Vec4 start;
} Scratch;

typedef struct {
    int sound;
} SoundSlot;

extern SoundSlot D_00220954;
extern unsigned int D_0020D138;
extern DamageInfo D_002326D8[];

extern float sqrtf(float x);
extern void func_07FAE8(Object *object, int notify);
extern void func_08FE08(Vec4 *position, unsigned int color, float size);
extern int func_021B80(float *distance, Hit *hit, const Vec4 *from, const Vec4 *direction, int mask, int filter, Object *ignored, float length);
extern int func_015C80(Player *player, int weapon, Actor *actor, int result);
extern int func_024F58(int slot, int team);
extern Object *func_154CD8(Object *object, Player *owner);
extern void func_153610(Actor *actor, Object *spawned);
extern void func_157798(Object *object, Vec4 *from);
extern void SND_PlayPositionalSound(int sound, Vec4 *position, float delay, void *handle, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void AddTo(Vec4 *out, const Vec4 *step)
{
    out->x += step->x;
    out->y += step->y;
    out->z += step->z;
}

static inline void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec4 *out, const Vec4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static inline void CopyDirection(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline float Direction(Vec4 *out, const Vec4 *in)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f) {
        CopyDirection(out, in);
        return 0.0f;
    }
    length = Sqrt(square);
    scale = 1.0f / length;
    Scale(out, in, scale);
    return length;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline float DamageOf(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->amount;
    case 2:
        return info->amount * 0.5f;
    }
    return info->amount;
}

static inline int Damage(Actor *actor, int level, const Vec4 *point, const Vec3 *direction, Object *source)
{
    DamageInfo *info;

    if (actor->actor_class->damage == 0)
        return -1;
    info = &D_002326D8[level];
    return actor->actor_class->damage(actor, DamageOf(info), info->element, info->hit_class, point, direction, source);
}

void func_155208(Object *object)
{
    Shot *shot = object->shot;
    Player *owner = shot->owner;
    Vec4 old;
    Vec4 now;
    Hit hit;
    Vec4 direction;
    Scratch scratch;
    float distance;
    Object *spawned;
    float length;
    int result;

    object->age += 1.0f;
    if (object->age >= owner->shot_life * (5.0000996589660645f / STEP)) {
        func_07FAE8(object, 1);
        return;
    }
    Copy(&old, &object->position);
    AddTo(&object->position, &shot->velocity);
    Copy(&now, &object->position);
    func_08FE08(&now, 0xFF3FCCFF, 10.0f);
    length = Direction(&direction, &shot->velocity);
    if ((unsigned char)func_021B80(&distance, &hit, &old, &direction, 0x28, 0, 0, length) && hit.actor != owner->actor) {
        Scale(&shot->velocity, &direction, distance * 0.8500000238418579f);
        Add(&object->position, &old, &shot->velocity);
        shot->length = distance * 0.8500000238418579f;
        if (hit.kind == 2 && hit.actor != shot->target && hit.actor->actor_class->damage != 0) {
            Subtract(&scratch.direction, &object->position, &old);
            Normalize(&scratch.direction);
            result = Damage(hit.actor, shot->level, &old, &scratch.direction, object);
            if (func_015C80(shot->owner, 2, hit.actor, result) && func_024F58(2, shot->owner->team) == 3) {
                spawned = func_154CD8(object, shot->owner);
                if (spawned != 0) {
                    func_153610(shot->target, spawned);
                    spawned->shot->owner = shot->owner;
                }
            }
        }
        shot->flags |= 1;
        if (D_00220954.sound != 0)
            SND_PlayPositionalSound(D_00220954.sound, &object->position, 0.0f, 0, D_0020D138);
    }
    Copy(&scratch.start, &old);
    func_157798(object, &old);
}
