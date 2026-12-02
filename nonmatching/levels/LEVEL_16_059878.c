/* Multiplayer linked-effect callback. The GNU EE division-padding link
 * is 2676 of 2692 bytes in Multiplayer 01, with 645 differing words from
 * the entry. The named sqrtf calls are displaced.
 * Revisit the stack lifetimes of the ribbon endpoints and verify the
 * local call and data roles at the other placements.
 */
typedef struct Actor Actor;
typedef struct EffectObject EffectObject;
typedef struct RibbonParticle RibbonParticle;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    char pad00[0x24];
    unsigned int id;
} EffectResource;

typedef struct {
    char pad00[0xDC];
    void (*update)(EffectObject *);
    char padE0[4];
    Actor *actor;
} EffectOwner;

struct EffectObject {
    char pad00[0x40];
    EffectResource *resource;
    char pad44[4];
    EffectOwner *owner;
};

typedef struct {
    char pad00[0x1D];
    unsigned char horizontal;
} TargetConfig;

typedef struct {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x14];
    TargetConfig *config;
} Target;

typedef struct {
    char pad00[0x14];
    unsigned int buttons;
} Input;

struct Actor {
    char pad00[0x30];
    Vec4 position;
    char pad40[0xC0 - 0x40];
    Input input;
    char padD8[0x100 - 0xD8];
    short state;
    char pad102[6];
    unsigned short action;
    unsigned short nextAction;
    char pad10C[0x5A4 - 0x10C];
    EffectObject *effect;
    char pad5A8[0x960 - 0x5A8];
    unsigned long flags;
    char pad968[0x9A0 - 0x968];
    int slot;
    char pad9A4[0x9CD - 0x9A4];
    unsigned char active;
    char pad9CE[0xB78 - 0x9CE];
    int mode;
    int progress;
    float rate;
    float distance;
    int elapsed;
    Target *target;
    float interpolation;
    float phase;
    Vec4 origin;
    Vec3 direction;
    char padBB4[0xBC9 - 0xBB4];
    unsigned char transition;
    char padBCA[1];
    unsigned char effectStarted;
};

extern EffectResource *D_001A1AB4;
extern Vec4 D_001A2470;
extern int D_001A2484, D_001A2480;
extern Vec3 D_001CCD38;

extern int func_0383A8(char *actor);
extern int func_0493F0(Actor *actor, int state, int mode, int enabled, float blend, float time);
extern void func_158050(void *target);
extern int func_0214E8(char *actor);
extern void func_0CC968(int type, int color, int object, const Vec3 *position,
                       int mode, float scale, float pitch, float spread, float f15, float f16);
extern void func_104778(Vec4 *output, EffectObject *matrix, Vec4 *input);
extern RibbonParticle *func_0D2A48(unsigned char mode, const Vec3 *from, const Vec3 *to,
                                  const Vec3 *direction, unsigned int colorA, unsigned int colorB,
                                  unsigned char fadeA, unsigned char fadeB, int type, int shape,
                                  unsigned char channel, unsigned char pool, float size, float time);
extern unsigned int func_000DC0(void);
extern void func_0CA868(int type, const Vec3 *position, const Vec3 *direction,
                       unsigned int colorA, unsigned int colorB, void *matrix, int mode, int tag,
                       float f12, float f13, float f14, float f15, float f16);
extern float sqrtf(float);

static __inline__ float lengthSquared(const Vec3 *v)
{
    return (v->x * v->x + v->y * v->y) + v->z * v->z;
}

static __inline__ void difference(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void scale(Vec3 *v, float amount)
{
    v->x *= amount;
    v->y *= amount;
    v->z *= amount;
}

static __inline__ void add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float interpolate(float start, float end, float progress)
{
    float square;
    if (progress <= 0.0001f)
        return start;
    if (0.999f <= progress)
        return end;
    square = progress * progress;
    return start + (end - start) * ((square * -2.0f) * progress + square * 3.0f);
}

void func_059878(EffectObject *object)
{
    Actor *actor = object->owner->actor;
    Vec4 transform;
    Vec3 end, delta, segment, from, to, facing;
    Vec3 *start;
    Target *target;
    float time, distance, squared, amount;
    unsigned int count, index, color;

    if (!actor->target || object->resource->id != 0x4B6F098C || func_0383A8((char *)actor))
        return;

    time = actor->interpolation + 1.0f;
    actor->interpolation = (time < 1.0f) ? time : 1.0f;

    if (actor->state != 0x25 && actor->action == 999) {
        if (1.0f <= actor->interpolation) {
            actor->state = 0x25;
            actor->transition = 0;
            func_0493F0(actor, 0x3B, 0, 1, 0.1f, 0.0f);
            func_158050(actor->target);
            target = actor->target;
            difference(&delta, &target->position.xyz, &actor->position.xyz);
            actor->distance = sqrtf(lengthSquared(&delta));
            target = actor->target;
            if (target->config->horizontal) {
                actor->mode = 4;
                difference(&actor->direction, &target->position.xyz, &actor->position.xyz);
                actor->direction.y = 0.0f;
                squared = lengthSquared(&actor->direction);
                if (!(squared < 0.0000002384185791015625f))
                    scale(&actor->direction, 0.20000001788139343f / sqrtf(squared));
            } else {
                actor->mode = 3;
                actor->distance = actor->interpolation - 1.0f;
                actor->origin = actor->position;
            }
            actor->elapsed = 0;
            actor->progress = 0;
            distance = actor->distance;
            actor->rate = (3.0f < distance) ? 0.80000007152557373f / (distance - 3.0f) : 1.0f;
        } else {
            Input *input = &actor->input;
            if (input) {
                int slotMode = func_0214E8((char *)actor);
                if (!(actor->effect && (actor->flags & (1UL << 37)) &&
                      actor->active && actor->slot != 1 && slotMode == 7 &&
                      (input->buttons & (D_001A1AB4->id == 2 ? 0x2200 : 0x2000) & 0x2000))) {
                    actor->effect->owner->update = 0;
                    actor->effect->owner->actor = actor;
                    actor->nextAction = 0;
                    actor->action = 0;
                    return;
                }
            }
        }
    }

    if (actor->effectStarted)
        return;
    actor->effectStarted = 1;
    func_0CC968(D_001A2484, 0xFF30FFFF, (int)object, &D_001A2470.xyz, 0,
                0.25f, 0.005f, 2.00003981590271f, 0.0f, 0.0f);
    func_0CC968(D_001A2480, 0xFF00FF00, (int)object, &D_001A2470.xyz, 0,
                0.5f, 0.005f, 2.00003981590271f, 0.0f, 0.0f);
    func_104778(&transform, object, &D_001A2470);
    start = &transform.xyz;
    time = actor->interpolation;
    target = actor->target;
    end.x = interpolate(start->x, target->position.xyz.x, time);
    end.y = interpolate(start->y, target->position.xyz.y, time);
    end.z = interpolate(start->z, target->position.xyz.z, start->z);
    difference(&delta, &end, start);
    distance = sqrtf(lengthSquared(&delta));
    count = (int)(distance / 0.4f);
    if (__builtin_fabsf(distance) < 0.0001f)
        return;

    segment = delta;
    scale(&segment, 0.4f / distance);
    from = segment;
    scale(&from, actor->phase);
    add(&from, &from, start);
    add(&to, &from, &segment);
    for (index = 0; index < count; ++index) {
        if (index == count - 1)
            to = end;
        color = (index == 0) ? 0x0000FF00 : 0x4000FF00;
        func_0D2A48(1, start, &to, &D_001CCD38, color, 0x4000FF00, 0, 0,
                    3, 13, 1, 0, 0.4f, 1.0f);
        func_0D2A48(0, start, &to, &D_001CCD38, 0xFF40FFFF, 0xFF40FFFF, 0, 0,
                    1, 12, 1, 0, 0.05f, 1.0f);
        *start = to;
        add(&to, &to, &segment);
    }

    difference(&facing, &((Target *)func_000DC0())->position.xyz, start);
    squared = lengthSquared(&facing);
    if (!(squared < 0.0000002384185791015625f))
        scale(&facing, 0.3f / sqrtf(squared));
    add(start, start, &facing);
    func_0CA868(1, start, &D_001CCD38, 0xFF30FFFF, 0xFF30FFFF, 0, 1, 10,
                0.0f, 1.0f, 0.07f, 0.0f, 0.005f);
    func_0CA868(0, start, &D_001CCD38, 0xFF00FF00, 0xFF00FF00, 0, 1, 10,
                0.0f, 0.5f, 0.07f, 0.0f, 0.005f);

    amount = actor->phase + 0.15f;
    actor->phase = amount;
    if (1.0f < amount)
        actor->phase = amount - 1.0f;
}
