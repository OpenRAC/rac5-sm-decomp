/* RAC5 role
 * Symbol: func_20C3C0
 * Name: RegisterHitAndPushBack
 * Kind: descriptive
 * Subsystem: Combat / Hit reaction
 * Confidence: medium
 * Behavior: Returns 0 when the target is already in the actor's hit table
 *   with kind 0x16. Otherwise adds it, plays one of two sounds chosen by a
 *   state flag, calls the target's hit slot with the given strength, and
 *   computes a point at a distance from the actor toward the target in the
 *   horizontal plane, 0.6 above the actor, for func_20C5E8; it then returns 1.
 * Evidence: func_220198 and func_2201E8 search and extend the table at 0x5C
 *   of the actor's state, func_088940 plays a sound with the four floats of
 *   the preset, and func_1FC3A8 returns the distance used. The effect made by
 *   func_20C5E8 is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x20C3C0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x20C3C0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int ids[8];
    unsigned char values[8];
    unsigned char count;
} HitList;

typedef struct {
    char pad_00[0x14];
    float setting[4];
} SoundPreset;

typedef struct Actor Actor;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Actor *self, int kind, float strength, int count, Vec3 *position, int a5, Actor *source);
} ActorMethods;

typedef struct {
    char pad_00[0x5C];
    HitList hits;
    char pad_88[2];
    unsigned char charged;
} State;

struct Actor {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    ActorMethods *methods;
    char pad_44[0x14];
    State *state;
};

extern SoundPreset *D_003EB3D0;
extern SoundPreset *D_003EB3D4;

extern int func_220198(HitList *list, Actor *item, int kind);
extern void func_2201E8(HitList *list, Actor *item, int kind);
extern float func_1FC3A8(Actor *actor);
extern void func_088940(Actor *actor, SoundPreset *sound, void **handle, int loop, int c4, int b1,
                        unsigned char priority, int b0, float f0, float f1, float f2, float f3);
extern void func_20C5E8(Actor *actor, float strength, Vec3 *position);
extern float sqrtf(float x);

static __inline__ void PlayPreset(Actor *actor, SoundPreset *sound)
{
    if (sound)
        func_088940(actor, sound, 0, 0, 0, 0, 0, 1,
                    sound->setting[0], sound->setting[1], sound->setting[2], sound->setting[3]);
}

static __inline__ void Hit(Actor *target, float strength, Actor *source)
{
    target->methods->hit(target, 2, strength, 1, 0, 0, source);
}

static __inline__ void FlatScale(Vec3 *out, float k)
{
    out->x = k * out->x;
    out->z = k * out->z;
}

static __inline__ int FlatSetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->z * v->z;

    if (square < 2.3841858e-7f)
        return 0;
    square = length / sqrtf(square);
    FlatScale(v, square);
    return 1;
}

static __inline__ void FlatDirection(Vec3 *out, const Vec3 *from, const Vec3 *to)
{
    out->x = to->x - from->x;
    out->z = to->z - from->z;
    FlatSetLength(out, 1.0f);
}

static __inline__ void Place(Vec3 *out, const Vec3 *from, float reach)
{
    out->x = out->x * reach + from->x;
    out->y = from->y + 0.6f;
    out->z = out->z * reach + from->z;
}

int func_20C3C0(Actor *actor, Actor *target, float strength, float damage)
{
    State *state = actor->state;
    Vec3 position;

    if (func_220198(&state->hits, target, 0x16))
        return 0;
    func_2201E8(&state->hits, target, 0x16);
    if (state->charged)
        PlayPreset(actor, D_003EB3D4);
    else
        PlayPreset(actor, D_003EB3D0);
    Hit(target, damage, actor);
    FlatDirection(&position, &actor->position, &target->position);
    Place(&position, &actor->position, func_1FC3A8(actor));
    func_20C5E8(actor, strength, &position);
    return 1;
}
