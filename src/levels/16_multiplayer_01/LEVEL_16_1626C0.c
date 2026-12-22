/* RAC5 role
 * Symbol: func_1626C0
 * Name: AreaStompAttack
 * Kind: descriptive
 * Subsystem: Enemies / Area attack
 * Confidence: medium
 * Behavior: Shows a particle burst at the actor's anchor point, sets flag 8
 *   of its motion record, starts a trail effect and plays a sound. It then
 *   collects up to 32 entities within the given range and, for each one that
 *   has a damage method and is not the actor's own controlled entity or
 *   friendly to it, passes damage entry 0x54, the entity position and the unit
 *   direction toward the actor to that method and reports the result with id
 *   13. Flag 8 is cleared at the end.
 * Evidence: func_01AA58 fills the nearby list, func_0383B8 is the same
 *   friend test as in LEVEL_16_1635D8, and the damage table D_001CDC28 with
 *   the factor D_001E0630 is read as in that function. func_021B90 and
 *   func_073518 play the sound. The name of the actor class is not proven by
 *   this body.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1626C0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x1626C0 */
typedef struct Entity Entity;

typedef struct {
    char pad00[0x20];
    int (*handle)(Entity *entity, int first, int second, float *position,
                  float *direction, Entity *source, float amount);
} Handler;

typedef struct {
    char pad00[0x59C];
    Entity *controlledEntity;
} Owner;

typedef struct {
    char pad00[0xC];
    unsigned short flags;
} Motion;

typedef struct {
    Owner *owner;
    Motion motion;
} State;

struct Entity {
    char pad00[0x10];
    float transformRows[8];
    float position[3];
    char pad3C[4];
    Handler *handler;
    char pad44[0x58 - 0x44];
    State *state;
};

typedef struct {
    float position[3];
    float a;
    float b;
    union {
        int word;
        float value;
    } zero;
    float c;
    char *params;
} Burst;

typedef struct {
    char pad00[0x14];
    float playback14;
    float playback18;
    float playback1C;
    float playback20;
} Sound;

typedef struct {
    int mode;
    float amount;
    int first;
    int second;
} HitPreset;

typedef struct {
    int handle;
} EffectSlot;

extern int D_001BDE5C;
extern int D_001BDE60;
extern EffectSlot D_001BDE64;
extern char D_001D5CB0[];
extern char D_001BDED8[];
extern char D_001BE580[];
typedef struct {
    HitPreset presets[128];
} HitTable;

extern HitTable D_001CDC28;
extern float D_001E0630;

extern void func_0732F8(Entity *object, float *out, int a, int b);
extern void func_0DAC90(unsigned int index, float *position);
extern void func_193310(int a, int b, Burst *spec, int count, float f0, float f1);
extern void func_18C2F8(int handle, float *position, float *matrixRows, char *a, char *b);
extern unsigned int func_021B90(unsigned int index);
extern void func_073518(Entity *object, Sound *sound, void *voice, int loop,
                        int c4, int b1, unsigned char priority, int start,
                        float f0, float f1, float f2, float f3);
extern unsigned int func_01AA58(Entity **out, int max, float *position,
                                 int a, int b, int c, int d, float range);
extern int func_015538(char *object);
extern int func_0383B8(Owner *owner, Entity *other);
extern int func_015458(Owner *owner, int wanted, Entity *object, int mode);
extern float sqrtf(float value);

static inline void Copy3(float *out, const float *source)
{
    out[0] = source[0];
    out[1] = source[1];
    out[2] = source[2];
}

static inline void Direction(float *out, const float *a, const float *b)
{
    float lengthSquared;

    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
    lengthSquared = out[0] * out[0] + out[1] * out[1] + out[2] * out[2];
    if (!(lengthSquared < 0.0000002384185791015625f)) {
        float inv = 1.0f / sqrtf(lengthSquared);

        out[0] *= inv;
        out[1] *= inv;
        out[2] *= inv;
    }
}

static inline HitPreset *GetPreset(int index)
{
    return &D_001CDC28.presets[index];
}

static inline int GetMode(HitPreset *preset)
{
    return preset->mode;
}

static inline float GetAmount(HitPreset *preset)
{
    if (GetMode(preset) != 0 && GetMode(preset) >= 0 && GetMode(preset) < 3)
        return D_001E0630 * preset->amount;
    return preset->amount;
}

static inline void SetFlags(Motion *motion, int flags)
{
    motion->flags |= flags;
}

static inline void ClearFlags(Motion *motion, int flags)
{
    motion->flags &= ~flags;
}

static inline int HitTarget(Entity *entity, int index, float *position, float *direction, Entity *source)
{
    Handler *handler = entity->handler;
    HitPreset *preset;
    float amount;

    if (handler->handle == 0)
        return -1;
    preset = GetPreset(index);
    amount = GetAmount(preset);
    return handler->handle(entity, preset->first, preset->second, position, direction, source, amount);
}

static inline int PlaySound(Entity *source, Sound *sound)
{
    if (sound != 0) {
        func_073518(source, sound, 0, 0, 0, 0, 0, 1, sound->playback14,
                    sound->playback18, sound->playback1C, sound->playback20);
        return 1;
    }
    return 0;
}

static inline int PlayPreset(Entity *source, int index)
{
    return PlaySound(source, (Sound *)func_021B90(index));
}

static inline void HitNearby(Entity *source, Motion *motion, float range)
{
    Entity *nearby[32];
    float direction[3];
    unsigned int count;
    unsigned int index;

    count = func_01AA58(nearby, 32, source->position, 0x129, 0x101, 0x36, 1, range);
    for (index = 0; index < count; index++) {
        Entity *entity = nearby[index];
        int result;

        if (entity == source->state->owner->controlledEntity)
            continue;
        if (entity->handler->handle == 0)
            continue;
        if (func_015538((char *)entity) && !func_0383B8(entity->state->owner, source))
            continue;

        Direction(direction, source->position, entity->position);
        result = HitTarget(entity, 0x54, entity->position, direction, source);
        func_015458(source->state->owner, 13, entity, result);
    }
    ClearFlags(motion, 8);
}

void func_1626C0(Entity *source, float range)
{
    float origin[3];
    Burst burst;
    State *state;
    float zero;

    func_0732F8(source, origin, 0, 0);
    func_0DAC90(7, origin);
    burst.zero.word = 0;
    Copy3(burst.position, origin);
    zero = burst.zero.value;
    burst.params = D_001D5CB0;
    burst.a = 0.5f;
    burst.b = 0.8f;
    burst.c = -0.5f;
    func_193310(D_001BDE5C, D_001BDE60, &burst, 25, zero, zero);

    state = source->state;
    SetFlags(&state->motion, 8);
    func_18C2F8(D_001BDE64.handle, source->position, source->transformRows, D_001BDED8, D_001BE580);
    PlayPreset(source, 3);
    HitNearby(source, &state->motion, range);
}
