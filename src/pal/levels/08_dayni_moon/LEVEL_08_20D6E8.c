/* RAC5 role
 * Symbol: func_20D6E8
 * Name: HitGroupMemberOnce
 * Kind: descriptive
 * Subsystem: Combat / Contacts
 * Confidence: medium
 * Behavior: Lets an object hit a target once. It does nothing when the
 *   target is already in the object's hit list or is not a member of the given
 *   world. Otherwise it emits a fan of dust from the contact point, plays a
 *   sound, calls the target's damage callback with event 2, adds the target to
 *   the list and pushes it along the object's facing with a strength divided
 *   by a value of its body record.
 * Evidence: func_10DCC8 emits a fan of particles from a matrix and limits,
 *   func_088940 plays a positional sound, the damage callback is taken from
 *   the target's class, and the push goes to the contact callback of the body
 *   record. D_00261B08 is the up vector. The name of the container object is
 *   not established.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x20EC40
 */

/* LEVEL_08.REL:0x20EC40 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    int pad00;
    void (*contact)(Object *object, Object *source, const Vec2 *impulse, const Vec2 *point, int begin);
    char pad08[8];
    float mass;
} Body;

typedef struct {
    Object *object;
    Body *body;
} Entry;

typedef struct {
    Entry entries[8];
    char pad40[4];
    unsigned char count;
} World;

typedef struct {
    char pad00[0x20];
    Object *hits[7];
    char pad3C[3];
    unsigned char hitCount;
} State;

typedef struct {
    char pad00[0x20];
    int (*damage)(Object *target, int event, int level, float damage, const Vec3 *from, const Vec3 *direction, Object *attacker);
} Class;

struct Object {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 position;
    char pad3C[4];
    Class *class;
    char pad44[0x58 - 0x44];
    void *state;
};

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
    float distanceMin;
    float distanceMax;
    float yaw;
    float pitch;
    float ground;
    float front;
    const void *style;
} Source;

extern void *D_00252A58;
extern const Vec3 D_00261B08;
extern const char D_002791C0[];
extern Sound *D_003EB420;

extern float sqrtf(float x);
extern void func_088940(Object *object, Sound *sound, void **voice, int loop, int c4, int b1, unsigned char priority, int b0,
                        float volume, float pitch, float near, float far);
extern void func_10DCC8(void *pool, Source *source, int requested, float start, float step);

static inline World *GetWorld(const Object *object)
{
    return object->state;
}

static inline Entry *FindEntry(const Object *world, const Object *object)
{
    Entry *entry = 0;
    unsigned int count = GetWorld(world)->count;
    unsigned int i;

    for (i = 0; i < count; i++) {
        if (object == GetWorld(world)->entries[i].object) {
            entry = &GetWorld(world)->entries[i];
            break;
        }
    }
    return entry;
}

static inline float NormalizeXZ(Vec3 *v)
{
    float square = v->x * v->x + v->z * v->z;
    float one = 1.0f;
    float length;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = sqrtf(square);
    square = one / length;
    v->x = square * v->x;
    v->z = square * v->z;
    return length;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Play(Object *object, Sound *sound)
{
    if (sound != 0)
        func_088940(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_20D6E8(Object *object, Object *world, Object *target, const Vec2 *point, float damage)
{
    State *state = object->state;
    Entry *entry;
    Source source;
    Vec2 impulse;
    float scale;
    unsigned int i;

    for (i = 0; i < state->hitCount; i++) {
        if (state->hits[i] == target)
            return;
    }
    entry = FindEntry(world, target);
    if (entry == 0)
        return;
    source.forward.x = point->x - object->position.x;
    source.forward.z = point->y - object->position.z;
    NormalizeXZ(&source.forward);
    source.forward.y = 0.0f;
    Copy(&source.up, &D_00261B08);
    Cross(&source.right, &source.up, &source.forward);
    source.position.x = point->x;
    source.position.z = point->y;
    source.position.y = object->position.y + 0.15f;
    source.yaw = 1.0471976f;
    source.pitch = 0.78539816f;
    source.distanceMin = 0.0f;
    source.distanceMax = 0.3f;
    source.front = 0.5f;
    source.style = D_002791C0;
    source.ground = object->position.y;
    Play(object, D_003EB420);
    func_10DCC8(D_00252A58, &source, 50, 0.0f, 0.0f);
    target->class->damage(target, 2, 1, damage, 0, 0, object);
    state->hits[state->hitCount] = target;
    scale = (0.33333334f * STEP) / entry->body->mass;
    impulse.x = scale * object->forward.x;
    impulse.y = scale * object->forward.z;
    state->hitCount++;
    entry->body->contact(target, object, &impulse, point, 1);
}
