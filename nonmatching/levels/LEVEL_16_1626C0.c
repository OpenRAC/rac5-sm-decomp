/* USA LEVEL_16 1626C0, MutantCow area effect. The gnu-ee-trial-divpad route
 * links 836 of 860 bytes with 120 differing words from +0x18. The sqrtf
 * site agrees. Reopen with the original temporary lifetimes and independent
 * bindings for each placement's local callees and data.
 */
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
    Owner *owner;
    char pad04[0xC];
    unsigned short flags;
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

extern int D_001BDE5C;
extern int D_001BDE60;
extern int D_001BDE64;
extern char D_001D5CB0[];
extern char D_001BDED8[];
extern char D_001BE580[];
extern HitPreset D_001CDC28[];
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

void func_1626C0(Entity *source, float range)
{
    float origin[3];
    Burst burst;
    Entity *nearby[32];
    float direction[3];
    State *state;
    Sound *sound;
    unsigned int count;
    unsigned int index;

    func_0732F8(source, origin, 0, 0);
    func_0DAC90(7, origin);
    burst.zero.word = 0;
    Copy3(burst.position, origin);
    burst.params = D_001D5CB0;
    burst.a = 0.5f;
    burst.b = 0.8f;
    burst.c = -0.5f;
    func_193310(D_001BDE5C, D_001BDE60, &burst, 25, burst.zero.value, burst.zero.value);

    state = source->state;
    state->flags |= 8;
    func_18C2F8(D_001BDE64, source->position, source->transformRows, D_001BDED8, D_001BE580);
    sound = (Sound *)func_021B90(3);
    if (sound != 0)
        func_073518(source, sound, 0, 0, 0, 0, 0, 1, sound->playback14,
                    sound->playback18, sound->playback1C, sound->playback20);

    count = func_01AA58(nearby, 32, source->position, 0x129, 0x101, 0x36, 1, range);
    for (index = 0; index < count; index++) {
        Entity *entity = nearby[index];
        HitPreset *preset = &D_001CDC28[0x54];
        int result;

        if (entity == source->state->owner->controlledEntity)
            continue;
        if (entity->handler->handle == 0)
            continue;
        if (func_015538((char *)entity) && !func_0383B8(entity->state->owner, source))
            continue;

        Direction(direction, source->position, entity->position);
        result = -1;
        if (entity->handler->handle != 0) {
            float amount = preset->amount;
            if (preset->mode > 0 && preset->mode < 3)
                amount *= D_001E0630;
            result = entity->handler->handle(entity, preset->first, preset->second,
                                            entity->position, direction, source, amount);
        }
        func_015458(source->state->owner, 13, entity, result);
    }
    state->flags &= 0xFFF7;
}
