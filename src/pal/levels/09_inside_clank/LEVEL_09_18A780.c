/* RAC5 role
 * Symbol: func_18A780
 * Name: UpdateNanoBot
 * Kind: descriptive
 * Subsystem: Enemies / NanoBot
 * Confidence: high
 * Behavior: Per-frame update of a NanoBot. It runs one of thirteen states:
 *   joining its group, hovering and roaming its volume, waiting until the
 *   player enters a trigger volume, appearing, vanishing, attacking with a
 *   tuned hit in reach, and dying, where it throws three random sparks per
 *   frame late in the animation. It then advances its age, releases its
 *   thruster particles when the object is no longer active and marks its
 *   lights as visible.
 * Evidence: The class callback table names this slot NanoBot::update;
 *   func_18B490 changes the state, func_18B900 and func_18B948 choose the
 *   attack and wait states, func_0810E8 tests the trigger volumes, func_0198A0
 *   deals the damage read from the tuning table and func_0E1630 emits the
 *   sparks. The meaning of single states is read from their actions.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x18BC08
 */

/* LEVEL_09.REL:0x18BC08 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

struct TriggerVolume;

typedef struct Moby Moby;

typedef struct {
    int unk_00;
    int height;
} Body;

typedef struct {
    char pad_00[0x2C];
    void *group;
    Body body;
    char pad_38[0x18];
    struct TriggerVolume *near_volume;
    struct TriggerVolume *far_volume;
    char pad_58[0xC];
    unsigned char slot;
    unsigned char hides;
    unsigned char watches_far;
    unsigned char has_thrusters;
    char pad_68[4];
    float age;
} Vars;

typedef struct {
    char pad_00[0x24];
    unsigned char visible;
    char pad_25[3];
    void *thrusters[1];
} Data;

typedef struct {
    char pad_00[0x28];
    void (*move)(Moby *moby);
} Callbacks;

typedef struct {
    char pad_00[0x10];
    Callbacks *callbacks;
} Class;

struct Moby {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *type;
    char pad_44;
    unsigned char state;
    unsigned char phase;
    char pad_47[0xD];
    Vars *vars;
    Data *data;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
};

typedef struct {
    float pad_00[8];
    float values[9][4][4];
} Tuning;

typedef struct {
    char pad_00[0x2C];
    unsigned int count;
} FollowerConfig;

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_001E0198;
extern float D_001F7440;
extern Tuning D_00203A00;
extern int D_002043F0;
extern float D_0020D7E0[];
extern float D_0020D810[];
extern const FollowerConfig D_0020D850;
extern float D_0037E900;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int func_014820(Moby *moby, float height, float reach, float cosine);
extern float *func_019740(void);
extern int func_0198A0(int element, int kind, Vec4 *position, Vec4 *direction, Moby *source, float damage, float lift);
extern int func_027298(void);
extern int func_02ECC8(float amount, Vars *vars, Moby *moby, float *settings, unsigned int flags);
extern int func_02F5C8(Vars *vars, Moby *moby, float *settings, unsigned int flags);
extern int func_02F910(Vars *vars, Moby *moby, void *group, int slot, float cosine, float reach, int flags);
extern void func_079108(Moby *moby, int notify);
extern float func_079528(Moby *moby);
extern int func_079550(Moby *moby, int mode);
extern void func_0795D8(Moby *moby, float start, unsigned int animation);
extern void func_0797A8(Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern int func_0810E8(const struct TriggerVolume *volume, const float *point);
extern void func_0940F0(void *particle);
extern void func_0E1630(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade, float roll, float spin, unsigned int color, float alpha, int layer, int kind, float drag, int a, int b, int c, unsigned int tint);
extern int func_1607E0(void *group, Moby *moby, Vars *vars, float low, float high);
extern void func_18B490(Moby *moby, int state);
extern void func_18B840(Moby *moby);
extern int func_18B900(Moby *moby);
extern int func_18B948(Moby *moby);
extern int func_1B4348(Body *body, Moby *moby, float height);

static inline float GetTuning(int column)
{
    return D_00203A00.values[D_002043F0 - 1][func_027298()][column];
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static inline void RandomDirection(Vec4 *out)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = SineFromCosine(angle, cosine);
    radius = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Scale(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void CountDown(Moby *moby)
{
    moby->timer -= (1.0f / 25.0f);
}

static inline void Play(Moby *moby, int animation)
{
    func_0797A8(moby, animation, 0.125f, 0, 1, 0.0f);
}

static inline void Move(Moby *moby)
{
    if (moby->type->callbacks->move != 0)
        moby->type->callbacks->move(moby);
}

static inline void Rest(Moby *moby)
{
    moby->timer = RandomRange(0.5f, 0.45f);
    Play(moby, 0);
    moby->phase = 3;
}

static inline void ReleaseParticle(void *particle)
{
    if (particle == D_001E0198.record)
        D_001E0198.record = 0;
    else
        func_0940F0(particle);
}

static inline int RandomInt(int count)
{
    return rand() % count;
}

static inline void EmitSpark(const Vec4 *position, const Vec4 *velocity, unsigned int color, float rate, float alpha, unsigned int tint)
{
    func_0E1630(3, position, velocity, 0.15f, (0.003f * STEP * STEP), 25.0f, 17.0f, 0.012f, 0.012f, color, alpha, 1, 14, rate, 0, 1, 0, tint);
}

void func_18A780(Moby *moby)
{
    Vars *vars = moby->vars;
    Data *data = moby->data;

    switch (moby->state) {
    case 0:
        vars->slot = func_1607E0(vars->group, moby, vars, 0.7f, 1.2f);
        func_18B490(moby, 5);
        break;
    case 1:
        func_18B490(moby, func_18B900(moby));
        break;
    case 2:
        func_0795D8(moby, 0.0f, 0);
        func_18B490(moby, 6);
        break;
    case 5:
        func_18B490(moby, func_18B900(moby));
        if (moby->phase == 0) {
            if (!func_02ECC8(D_001F7440, vars, moby, D_0020D7E0, 0)) {
                Play(moby, 0);
                moby->timer = RandomRange(2.0f, 10.0f);
                moby->phase = 1;
            }
        } else if (moby->phase == 1) {
            CountDown(moby);
            if (moby->timer <= 0.0f) {
                Play(moby, 1);
                moby->phase = 3;
            }
        } else if (moby->phase == 3) {
            if (func_079550(moby, 0)) {
                Play(moby, 4);
                func_18B840(moby);
                moby->phase = 0;
            }
        }
        Move(moby);
        break;
    case 6:
        if (vars->watches_far) {
            if (func_0810E8(vars->far_volume, func_019740()))
                func_18B490(moby, 7);
        } else {
            CountDown(moby);
            if (moby->timer <= 0.0f && func_0810E8(vars->near_volume, func_019740()))
                func_18B490(moby, 7);
        }
        break;
    case 7:
        CountDown(moby);
        if (moby->timer <= 0.0f) {
            moby->flags &= ~0x400;
            moby->flags &= ~0x20;
            moby->flags &= ~0x800;
            func_18B490(moby, 9);
        }
        break;
    case 8:
        CountDown(moby);
        if (moby->timer <= 0.0f)
            func_18B490(moby, 2);
        break;
    case 9:
        if (func_18B948(moby)) {
            func_18B490(moby, 10);
            break;
        }
        if (moby->phase == 0) {
            int result = func_02F910(vars, moby, vars->group, vars->slot, 0.9f, 2.0f, 0);

            if (result == 2) {
                moby->phase = 1;
                Play(moby, 2);
            } else if (result == 1) {
                Rest(moby);
            } else {
                func_02F5C8(vars, moby, D_0020D810, 0);
            }
        } else if (moby->phase == 1) {
            if (func_079528(moby) >= 0.6f) {
                if (func_014820(moby, 0.5f, 4.0f, 0.9f)) {
                    float damage = GetTuning(0);

                    func_0198A0(2, 1, &moby->position, &moby->forward, moby, damage, 1.0f);
                }
                moby->phase = 2;
            }
        } else if (moby->phase == 2) {
            if (func_079550(moby, 0))
                Rest(moby);
        } else if (moby->phase == 3) {
            CountDown(moby);
            if (moby->timer <= 0.0f) {
                Play(moby, 3);
                moby->phase = 0;
            }
        }
        Move(moby);
        break;
    case 10:
        func_18B490(moby, func_18B900(moby));
        if (func_079550(moby, 1)) {
            if (vars->hides)
                func_18B490(moby, 8);
            else
                func_18B490(moby, 5);
        }
        break;
    case 11:
        if (func_1B4348(&vars->body, moby, 0.7f))
            vars->body.height = 0;
        if (func_079528(moby) >= 0.46666666865348816f) {
            Vec4 position;
            Vec4 velocity;
            unsigned int color = 0xFFFF0000;
            unsigned int i;

            position.w = 1.0f;
            velocity.w = 1.0f;
            for (i = 0; i < 3; i++) {
                int shade;
                const Vec4 *direction;
                float rate;
                float alpha;

                RandomDirection(&position);
                AddScaled(&position, &moby->position, &position, 0.25f);
                RandomDirection(&velocity);
                AddScaled(&velocity, &moby->up, &velocity, 0.15f);
                Scale(&velocity, (0.05000000447034836f * STEP));
                shade = RandomInt(50) + 1;
                color |= shade << 8;
                color |= shade;
                rate = RandomRange(0.0f, 0.0f);
                alpha = D_0037E900;
                direction = &velocity;
                EmitSpark(&position, direction, color, rate, alpha, 0xFFFFFFFF);
            }
        }
        if (func_079550(moby, 0)) {
            moby->position.y += 1.0f;
            if (vars->hides) {
                func_079108(moby, 1);
            } else {
                func_079108(moby, 1);
                return;
            }
        }
        break;
    case 12:
        if (func_079550(moby, 0))
            func_18B490(moby, 9);
        break;
    }
    vars->age += (1.0f / 25.0f);
    if (!(moby->flags & 0x200) && vars->has_thrusters) {
        unsigned int i;

        for (i = 0; i < D_0020D850.count; i++) {
            if (data->thrusters[i] != 0) {
                ReleaseParticle(data->thrusters[i]);
                data->thrusters[i] = 0;
            }
        }
        vars->has_thrusters = 0;
    }
    data->visible = 1;
}
