/* RAC5 role
 * Symbol: func_19F2D0
 * Name: UpdateTinyCar
 * Kind: descriptive
 * Subsystem: Level 07 / Tiny car
 * Confidence: high
 * Behavior: Runs the state machine of the tiny car. It first puts the player
 *   at a marker, then waits near the entry volume, bobbing up and down, and
 *   shows a prompt. When the player confirms, it fades out and moves along its
 *   path, and at the other end it gives control back to the player. In the
 *   taken state it draws two pulsing and turning glows and watches the exit
 *   volume in the same way for the ride back.
 * Evidence: The class table names this function Lvl07TinyCar::update.
 *   func_086800 is a placement of the point in volume test, func_1354B0
 *   returns the text for the two prompt keys and func_08A058 the pressed
 *   buttons. func_0A8000 and func_0A8038 run the fade, and the round sources
 *   of func_19FBE8, func_1A0178 and func_1A04D0 switch, start and move the
 *   car. The meaning of the ability bit tested before the ride back is not
 *   established.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1A0750
 */

/* LEVEL_07.REL:0x1A0750 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Object Object;
typedef struct Volume Volume;
typedef struct Voice Voice;

typedef struct {
    Volume *entry;
    Volume *exit;
    Object *marker;
    int link;
    void *path;
    Object *guard;
} Config;

typedef struct {
    float angle;
    float angle_step;
    float phase;
    float phase_step;
    float size;
    float swing;
    int pad18;
} Glow;

typedef struct {
    char pad00[0x30];
    Vec3 place;
    char pad3C[0x4C - 0x3C];
    Glow glows[2];
    Voice *voice;
    u8 forward;
} State;

struct Object {
    Matrix matrix;
    char pad40[5];
    u8 phase;
    u8 step;
    char pad47[0x54 - 0x47];
    Config *config;
    State *state;
    char pad5C[0x64 - 0x5C];
    int flags;
    char pad68[0x70 - 0x68];
    float time;
};

typedef struct {
    Matrix matrix;
    char pad040[0x100 - 0x40];
    short action;
    short next_action;
    char pad104[0x200 - 0x104];
    Vec4 facing;
    Vec4 heading;
    char pad220[0x2DC - 0x220];
    float ground;
    float last_ground;
    char pad2E4[0x334 - 0x2E4];
    int locked;
    char pad338[0x59C - 0x338];
    Object *body;
    char pad5A0[0x960 - 0x5A0];
    u64 abilities;
} Player;

typedef struct {
    char pad00[0xB0];
    int texture;
} Textures;

typedef struct {
    char pad00[0x14];
    float ratios[4];
} Sound;

extern Player D_0024AA40;
extern Textures D_002AD6C0;
extern const float D_00239E88[2];
extern Sound *D_0021D0A4;

extern u32 func_1FF5F0(float);
extern float sinf(float);
extern float cosf(float);
extern float sqrtf(float);
extern float fmodf(float, float);
extern void func_19FBE8(Object *, int);
extern int func_1896B8(Object *);
extern int func_086800(const Volume *, const Vec4 *);
extern char *func_1354B0(int);
extern void func_0B7508(void *, void *, void *, void *);
extern int func_08A058(int);
extern void func_0038B8(Vec4 *, int, float, int);
extern void func_09DFE0(Vec4 *, u32, int, float, float, int, float, float);
extern int func_06B888(Player *);
extern void func_06B748(Player *, int);
extern void func_04E128(Player *, Vec4 *);
extern int func_04E260(Player *);
extern void func_0A8000(int, u32, u8, u8, u8, int);
extern int func_0A8038(int);
extern void func_03C610(Player *, int);
extern void func_04E398(Player *);
extern void func_04E348(Player *);
extern void func_04C4D8(Player *, Object *);
extern void func_1A0178(Object *);
extern int func_1A04D0(Object *);
extern void func_082B38(Object *, Sound *, Voice **, int, int, int, u8, int, float, float, float, float);
extern void func_082CA0(Voice *);
extern void func_089EB8(u32);
extern void func_04E1B8(Player *, Vec4 *, int);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline float WrapAngle(float x)
{
    if (x > 3.1415927410125732f)
        x -= 6.2831854820251465f;
    else if (x < -3.1415927410125732f)
        x += 6.2831854820251465f;
    return x;
}

static inline void DrawGlows(Vec4 *position, Glow *glow)
{
    int i;

    for (i = 0; i < 2; glow++, i++) {
        float phase;
        float kind;
        int handle;
        u32 flags;
        float size;
        float angle;
        float c;
        float s;

        glow->angle = WrapAngle(glow->angle + glow->angle_step);
        phase = WrapAngle(glow->phase + glow->phase_step);
        kind = D_00239E88[i];
        glow->phase = phase;
        handle = func_1FF5F0(kind);
        flags = (D_002AD6C0.texture << 16) | 0x80007045;
        size = glow->size + glow->swing * sinf(phase);
        angle = glow->angle;
        c = cosf(angle);
        s = Sqrt(1.0f - c * c);
        if (angle < 0.0f)
            s = -s;
        func_09DFE0(position, flags, handle, size, size, -100, c, s);
    }
}

static inline int FadeOut(void)
{
    func_0A8000(0, 0xFF000000, 0x26, 0x26, 0x1F, 0);
    return func_0A8038(0);
}

static inline void Play(Object *object, Sound *sound, State *state)
{
    if (sound)
        func_082B38(object, sound, &state->voice, 0, 0, 0, 0, 1, sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
}

static inline void Stop(Voice *voice)
{
    if (voice)
        func_082CA0(voice);
}

static inline Player *GetPlayer(void)
{
    return &D_0024AA40;
}

void func_19F2D0(Object *object)
{
    Config *config = object->config;
    State *state = object->state;

    if (object->phase == 0) {
        Object *marker;

        func_19FBE8(object, 1);
        marker = config->marker;
        func_1896B8(marker);
        marker->flags &= ~0x10;
        GetPlayer()->last_ground = GetPlayer()->ground = marker->matrix.position.y;
        Copy(&GetPlayer()->heading, &marker->matrix.forward);
        Copy(&GetPlayer()->facing, &marker->matrix.forward);
        Copy(&GetPlayer()->matrix.position, &marker->matrix.position);
    } else if (object->phase == 1) {
        if (DistanceSquared(&GetPlayer()->matrix.position, &object->matrix.position) <= 400.0f) {
            object->time += (0.05000000447034836f * STEP);
            fmodf(object->time, 6.2831854820251465f);
            object->matrix.position.y = state->place.y + sinf(object->time) * 0.3f;
        }
        if (func_086800(config->entry, &GetPlayer()->matrix.position)) {
            func_0B7508(0, func_1354B0(0x169D), 0, 0);
            if (func_08A058(1) & 0x1000) {
                state->forward = 1;
                object->phase = 4;
                object->step = 0;
            }
        }
        if (!(config->guard->flags & 0x20) && config->guard->phase == 7)
            func_19FBE8(object, 2);
    } else if (object->phase == 2) {
        Vec4 *position;

        if (object->step == 0) {
            func_0038B8(&GetPlayer()->matrix.forward, 0x7FFFFFFF, 1.0f, 3);
            object->step = 1;
        }
        position = &object->matrix.position;
        DrawGlows(position, state->glows);
        if (func_086800(config->exit, &GetPlayer()->matrix.position)) {
            func_0B7508(0, func_1354B0(0x169C), 0, 0);
            if (func_08A058(1) & 0x1000) {
                if ((GetPlayer()->abilities & 0x200000000UL) || func_06B888(GetPlayer())) {
                    if (func_06B888(GetPlayer()))
                        func_06B748(GetPlayer(), 0);
                    func_04E128(GetPlayer(), position);
                    object->step = 0;
                    state->forward = 0;
                    object->phase = 3;
                }
            }
        }
    } else if (object->phase == 3) {
        if (object->step == 0) {
            DrawGlows(&object->matrix.position, state->glows);
            if (func_04E260(GetPlayer()) && FadeOut()) {
                func_03C610(GetPlayer(), 1);
                GetPlayer()->body->flags &= ~0x20;
                func_04E398(GetPlayer());
                func_04E348(GetPlayer());
                func_04C4D8(GetPlayer(), object);
                func_1A0178(object);
                object->step = 1;
                Play(object, D_0021D0A4, state);
            }
        } else if (object->step == 1) {
            if (func_1A04D0(object))
                object->step = 2;
        } else if (object->step == 2) {
            if (FadeOut()) {
                GetPlayer()->action = 0;
                GetPlayer()->next_action = 0;
                func_089EB8(2);
                func_19FBE8(object, 0);
                Stop(state->voice);
            }
        }
    } else if (object->phase == 4) {
        if (object->step == 0) {
            if (FadeOut()) {
                func_1A0178(object);
                object->step = 1;
                Play(object, D_0021D0A4, state);
            }
        } else if (object->step == 1) {
            if (func_1A04D0(object))
                object->step = 2;
        } else if (object->step == 2) {
            func_19FBE8(object, 2);
            func_04E1B8(GetPlayer(), &object->matrix.position, config->link);
            GetPlayer()->locked = 0;
            func_03C610(GetPlayer(), 1);
            Stop(state->voice);
        }
    }
}
