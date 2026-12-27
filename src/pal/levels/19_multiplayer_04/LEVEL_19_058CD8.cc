/* RAC5 role
 * Symbol: func_058CD8
 * Name: UpdateSwingBeam
 * Kind: descriptive
 * Subsystem: Multiplayer / Swing target
 * Confidence: medium
 * Behavior: Callback of the beam object an actor fires at a swing target.
 *   The reach of the beam grows to one. When it is full the actor changes to
 *   state 0x25, its distance and direction to the target are stored and the
 *   pull rate is set; if the player lets go before that, the beam is
 *   cancelled. Once per frame it draws two sparks at the hand, a row of ribbon
 *   pieces of 0.4 units from the hand to the current end of the beam with a
 *   running offset, and two glows at the end.
 * Evidence: The object is accepted only when its resource id is 0x4B6F098C.
 *   func_0D2320 is the accepted beam segment routine and func_0CA140 and
 *   func_0CC240 are the accepted sprite and particle routines. The end is a
 *   smooth blend of the start and the target position by the field at 0xB90,
 *   and the buttons 0x2000 and 0x200 are tested against the held weapon
 *   resource D_001A2C34.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x058DF8
 */

/* LEVEL_19.REL:0x058DF8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x24];
    unsigned int id;
} Resource;

struct Effect;
struct Actor;

typedef struct {
    char pad00[0xDC];
    void (*update)(struct Effect *);
    char padE0[4];
    struct Actor *actor;
} Owner;

typedef struct Effect {
    char pad00[0x40];
    Resource *resource;
    char pad44[4];
    Owner *owner;
} Effect;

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

typedef struct Actor {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x80];
    Input input;
    char padD8[0x28];
    short state;
    char pad102[6];
    unsigned short action;
    unsigned short next_action;
    char pad10C[0x498];
    Effect *effect;
    char pad5A8[0x3B8];
    unsigned long flags;
    char pad968[0x38];
    int slot;
    char pad9A4[0x29];
    unsigned char active;
    char pad9CE[0x1AA];
    int mode;
    int progress;
    float rate;
    float distance;
    int elapsed;
    Target *target;
    float reach;
    float offset;
    Vec4 origin;
    Vec3 direction;
    char padBB4[0x15];
    unsigned char transition;
    char padBCA[1];
    unsigned char drawn;
} Actor;

extern "C" {
extern Resource *D_001A2C34;
extern Vec4 D_001A35F0;
extern int D_001A3600;
extern int D_001A3604;
extern Vec3 D_001CDF38;

extern float sqrtf(float x);
extern Target *func_000DC0(void);
extern int func_021128(Actor *actor);
extern int func_037638(Actor *actor);
extern int func_048680(Actor *actor, unsigned int state, float blend, int mode, int enabled, float time);
extern void func_0CA140(int kind, const Vec4 *position, const Vec3 *direction, float speed, float size, unsigned int start, unsigned int end, float period, float decay, float angle, const void *matrix, int count, int texture);
extern void func_0CC240(int type, float scale, float pitch, unsigned int color, Effect *effect, const Vec4 *position, float spread, int mode, float a, float b);
extern void *func_0D2320(unsigned char group, const Vec4 *from, const Vec4 *to, const Vec3 *drift, float width, unsigned int first, unsigned int second, float life, unsigned char first_fade, unsigned char second_fade, int count, int kind, unsigned char flag, unsigned char pool);
extern void func_104E88(Vec4 *out, const Effect *matrix, const Vec4 *point);
extern void func_1523F0(Target *target);

}

inline const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

inline void Subtract(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

inline void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

inline void ScaleTo(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

inline void Add(Vec4 *v, const Vec3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec3 *b, float scale)
{
    out->x = scale * b->x + a->x;
    out->y = scale * b->y + a->y;
    out->z = scale * b->z + a->z;
}

inline void AddTo(Vec4 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

inline float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

inline float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

inline void SetLength(Vec3 *v, float length)
{
    float square = LengthSquared(v);

    if (!(square < 2.3841858e-7f))
        Scale(v, length / sqrtf(square));
}

inline float Blend(const float *from, const float *to, float t)
{
    float square;

    if (t <= 0.0001f)
        return *from;
    if (0.999f <= t)
        return *to;
    square = t * t;
    return (*to - *from) * (square * -2.0f * t + square * 3.0f) + *from;
}

inline void BlendPosition(Vec4 *out, const Vec4 *from, const Vec4 *to, float t)
{
    out->x = Blend(&from->x, &to->x, t);
    out->y = Blend(&from->y, &to->y, t);
    out->z = Blend(&from->z, &to->z, t);
}

inline bool CanSwing(const Actor *actor)
{
    return actor->active && actor->slot != 1;
}

inline unsigned int GetSwingButton(const Input *input)
{
    return D_001A2C34->id == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000;
}

extern "C" void func_058CD8(Effect *object)
{
    Actor *actor = object->owner->actor;
    Vec4 start;
    Vec4 end;
    Vec3 delta;
    Vec3 step;
    Vec4 from;
    Vec4 to;
    Vec3 facing;
    float length;
    unsigned int count;
    unsigned int i;

    if (actor->target == 0 || object->resource->id != 0x4B6F098C || func_037638(actor))
        return;
    {
        float reach = actor->reach + 1.0f;
        float full = 1.0f;

        actor->reach = *Min(&reach, &full);
    }
    if (actor->state != 0x25 && actor->action == 999) {
        if (1.0f <= actor->reach) {
            actor->state = 0x25;
            actor->transition = 0;
            func_048680(actor, 0x3B, 0.1f, 0, 1, 0.0f);
            func_1523F0(actor->target);
            actor->distance = sqrtf(DistanceSquared(&actor->target->position, &actor->position));
            if (actor->target->config->horizontal) {
                actor->mode = 4;
                Subtract(&actor->direction, &actor->target->position, &actor->position);
                actor->direction.y = 0.0f;
                SetLength(&actor->direction, 0.24f);
            } else {
                actor->mode = 3;
                actor->distance -= 1.0f;
                Copy(&actor->origin, &actor->position);
            }
            actor->elapsed = 0;
            actor->progress = 0;
            if (3.0f < actor->distance)
                actor->rate = 0.96f / (actor->distance - 3.0f);
            else
                actor->rate = 1.0f;
        } else {
            Input *input = &actor->input;

            if (input != 0) {
                int mode = func_021128(actor);

                if (!(actor->effect != 0 && (actor->flags & (1UL << 37)) && CanSwing(actor) && mode == 7 && GetSwingButton(input))) {
                    actor->effect->owner->update = 0;
                    actor->effect->owner->actor = actor;
                    actor->action = 0;
                    actor->next_action = 0;
                    return;
                }
            }
        }
    }
    if (actor->drawn)
        return;
    actor->drawn = 1;
    func_0CC240(D_001A3604, 0.25f, (0.005f * STEP), 0xFF30FFFF, object, &D_001A35F0, 1.6666999f, 0, 0.0f, 0.0f);
    func_0CC240(D_001A3600, 0.5f, (0.005f * STEP), 0xFF00FF00, object, &D_001A35F0, 1.6666999f, 0, 0.0f, 0.0f);
    func_104E88(&start, object, &D_001A35F0);
    BlendPosition(&end, &start, &actor->target->position, actor->reach);
    Subtract(&delta, &end, &start);
    length = Length(&delta);
    count = (int)(length / 0.4f);
    if (__builtin_fabsf(length) < 0.0001f)
        return;
    Copy(&from, &start);
    ScaleTo(&step, &delta, 0.4f / length);
    AddScaled(&from, &start, &step, actor->offset);
    AddTo(&to, &from, &step);
    for (i = 0; i < count; i++) {
        if (i == count - 1)
            Copy(&to, &end);
        func_0D2320(1, &start, &to, &D_001CDF38, 0.4f, i ? 0x4000FF00 : 0xFF00, 0x4000FF00, 1.0f, 0, 0, 3, 13, 1, 0);
        func_0D2320(0, &start, &to, &D_001CDF38, 0.05f, 0xFF40FFFF, 0xFF40FFFF, 1.0f, 0, 0, 1, 12, 1, 0);
        Copy(&start, &to);
        Add(&to, &step);
    }
    Subtract(&facing, &func_000DC0()->position, &start);
    SetLength(&facing, 0.3f);
    Add(&start, &facing);
    func_0CA140(1, &start, &D_001CDF38, 0.0f, 1.0f, 0xFF30FFFF, 0xFF30FFFF, 0.07f, 0.0f, (0.005f * STEP), 0, 1, 10);
    func_0CA140(0, &start, &D_001CDF38, 0.0f, 0.5f, 0xFF00FF00, 0xFF00FF00, 0.07f, 0.0f, (0.005f * STEP), 0, 1, 10);
    actor->offset += (0.15f * STEP);
    if (1.0f < actor->offset)
        actor->offset -= 1.0f;
}
