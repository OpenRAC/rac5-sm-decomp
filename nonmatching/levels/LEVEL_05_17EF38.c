/* RAC5 role
 * Symbol: func_17EF38
 * Name: UpdateBeamEmitter
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: medium
 * Behavior: Per-frame effect of a beam emitter. It turns the spin angle,
 *   scrolls the beam texture, throws twenty sparks and fades the beam while
 *   the player faces the emitter, and queues the beam model with its
 *   matrix, scroll and color.
 * Evidence: The facing test uses the forward vector of the player and a
 *   limit of -0.8. The model queue is the array D_00382FA0 with 34 entries.
 *   What the beam belongs to in the level is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x17EF38; 1 USA placements
 */

/* USA LEVEL_05.REL:0x17EF38, 1260 bytes, 1 placement; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 1260 bytes; 29 differing words by position, 30 after alignment; first difference
 * +0x328. No matching credit.
 * Remaining difference: float registers in the matrix block, and the order of two loads and
 * four stores there. The translation row is computed and stored after the two scaled rows,
 * which settles the saved registers. Retail gives the three values of that row $f12 to
 * $f14, after all other values of the block; here they get $f1, $f2 and $f5. With another
 * order of the statements every instruction stands where retail has it, and 34 words differ
 * in float registers only.
 * Reopen with a form in which the three values of the translation row live longer than one
 * block.
 */
/* LEVEL_05:0x17EF38 -- per-frame effect of a beam emitter: turns the spin angle, scrolls the beam texture, throws sparks and fades the beam when the player faces it, and queues the beam model in every active channel. */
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

    AddWrapped(&emitter->spin, 0.10000000894069672f, 0.0f, 6.2831854820251465f);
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
    {
        const Vec4 *forward = &emitter->forward;
        const Vec4 *position = &emitter->position;
        float m1z, n1y, n1x, py, fx, cx, n2x, fy, m2y, n1z, ax, m2z, fz, n2z, bx, dx, ay, bz;

        m1z = matrix[1].z;
        n1y = (matrix[1].y) * 3.3f;
        n1x = (matrix[1].x) * 3.3f;
        py = position->y;
        fx = forward->x;
        cx = fx * 5.0f;
        n2x = (matrix[2].x) * 5.0f;
        fy = forward->y;
        m2y = matrix[2].y;
        matrix[1].x = n1x;
        matrix[2].y = (m2y * 5.0f);
        n1z = m1z * 3.3f;
        ax = fx * 1.5f;
        m2z = matrix[2].z;
        fz = forward->z;
        n2z = m2z * 5.0f;
        bx = (position->x) + ax;
        matrix[2].z = n2z;
        matrix[1].z = n1z;
        dx = bx + cx;
        matrix[3].x = dx;
        matrix[1].y = n1y;
        ay = fy * 1.5f;
        matrix[2].x = n2x;
        bz = (position->z) + (fz * 1.5f);
        matrix[3].y = ((py + ay) + (fy * 5.0f));
        matrix[3].z = (bz + (fz * 5.0f));
    }
    DrawBeam(D_00382FA0, 34, D_001F76F8, matrix, &beam->scroll, &D_002109E8, color);
}
