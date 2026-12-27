/* RAC5 role
 * Symbol: func_17EF38
 * Name: UpdateEyeBeam
 * Kind: inferred
 * Subsystem: Moby / Lvl05Eye
 * Confidence: medium
 * Behavior: Per-frame effect of the beam of an emitter. It advances and
 *   wraps the spin angle and the texture scroll, throws twenty sparks and
 *   fades the beam when the flattened player direction points against the beam
 *   by more than 0.8, then scales and shifts a copy of the emitter matrix and
 *   queues the beam model in every active channel.
 * Evidence: The update callback of the class Lvl05Eye calls it while the
 *   player is inside the trigger volume. func_0011D8 returns the player
 *   record, func_099F88 receives a point, a direction, a texture, a color and
 *   two random angles, func_11F8B8 fills the matrix from the emitter and
 *   func_095FD0 receives the model D_00382FA0 with a parameter block. The
 *   original name is not known.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x180390
 */

/* LEVEL_05.REL:0x180390 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned int u32;

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct { float u, v; } Vec2;

typedef struct {
    char pad00[0x1C];
    Vec2 scroll;
} Beam;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x58 - 0x40];
    Beam *beam;
    char pad5C[0x70 - 0x5C];
    float spin;
} Emitter;

typedef struct {
    int kind;
    Vec3 *matrix;
    Vec2 offset;
    Vec2 scale;
    u32 color;
} DrawParams;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Player;

extern u32 D_001E57F4;
extern int D_001F76F8;
extern int D_001F76FC;
extern Vec4 D_00206D98;
extern Vec2 D_002109E8;
extern Vec2 D_002109F0;
extern int D_002884E8[];
extern int D_002884F0[];
extern int D_002884F8[];
extern int D_00382FA0[];

extern int rand(void);
extern float fabsf(float);
extern Player *func_0011D8(void);
extern void func_099F88(Vec3 *, Vec4 *, int, u32, float, float, float, float);
extern void func_11F8B8(Vec3 *, Vec4 *);
extern int func_095FD0(int *model, int count, int texture, int d, int e, DrawParams *params, u32 channel);

static inline float WrapRange(float *p, float min, float max)
{
    float a = *p;

    if (a < min) {
        a = *p = max - (min - a);
    } else if (a > max) {
        a = *p = (a - max) + min;
    }
    return a;
}

static inline void AddWrapped(float *value, float step, float low, float high)
{
    *value += step;
    WrapRange(value, low, high);
}

static inline void AddScaled(Vec3 *out, const Vec4 *a, const Vec4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static inline void Advance(Vec3 *v, const Vec4 *b, float s)
{
    v->x += b->x * s;
    v->y += b->y * s;
    v->z += b->z * s;
}

static inline void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void ScaleRows(Vec3 *matrix, float x, float y, float z)
{
    Scale(&matrix[0], x);
    Scale(&matrix[1], y);
    Scale(&matrix[2], z);
}

static inline const Vec4 *PlayerForward(void)
{
    if (func_0011D8())
        return &func_0011D8()->forward;
    return &D_00206D98;
}

static inline float DotFlat(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static inline void ThrowSpark(Vec3 *point, Vec4 *direction, float amount, float size, float speed)
{
    float pitch = RandomRange(-3.1415927410125732f, 3.1415927410125732f);
    float yaw = RandomRange(-3.1415927410125732f, 3.1415927410125732f);

    func_099F88(point, direction, D_001F76FC, 0xFF2222FF, amount * size, amount * speed, pitch, yaw);
}

static inline void Draw(int *model, int count, int texture, DrawParams *params)
{
    u32 i;
    int mask;

    for (i = 0; i < 1; i++) {
        mask = 1 << i;
        if (D_001E57F4 & mask) {
            D_002884E8[i] = 0;
            D_002884F0[i] = 0;
            D_002884F8[i] = -1;
            func_095FD0(model, count, texture, 0, 0, params, i);
        }
    }
}

static inline void DrawBeam(int *model, int count, int texture, Vec3 *matrix, const Vec2 *offset, const Vec2 *scale, u32 color)
{
    DrawParams params;

    params.kind = 15;
    params.matrix = matrix;
    params.offset = *offset;
    params.scale = *scale;
    params.color = color;
    Draw(model, count, texture, &params);
}

void func_17EF38(Emitter *emitter)
{
    Beam *beam = emitter->beam;
    Vec3 point;
    Vec3 matrix[4];
    float facing;
    float amount;
    u32 color;
    u32 i;

    AddWrapped(&emitter->spin, (0.10000000894069672f * STEP), 0.0f, 6.2831854820251465f);
    AddWrapped(&beam->scroll.u, D_002109F0.u, 0.0f, 1.0f);
    AddWrapped(&beam->scroll.v, D_002109F0.v, 0.0f, 1.0f);
    color = 0xFFFFFFFF;
    AddScaled(&point, &emitter->position, &emitter->forward, 1.75f);
    facing = DotFlat(PlayerForward(), &emitter->forward);
    if (facing < -0.8f) {
        amount = (fabsf(facing) - 0.8f) / (1.0f - 0.8f);
        color = (color & 0xFFFFFF) | ((255 + (int)(amount * -255.0f)) << 24);
        for (i = 0; i < 20; i++) {
            ThrowSpark(&point, &emitter->forward, amount, 0.1f, 1.5f);
        }
    }
    func_11F8B8(matrix, &emitter->right);
    ScaleRows(matrix, 1.0f, 3.3f, 5.0f);
    AddScaled(&matrix[3], &emitter->position, &emitter->forward, 1.5f);
    Advance(&matrix[3], &emitter->forward, 5.0f);
    DrawBeam(D_00382FA0, 34, D_001F76F8, matrix, &beam->scroll, &D_002109E8, color);
}
