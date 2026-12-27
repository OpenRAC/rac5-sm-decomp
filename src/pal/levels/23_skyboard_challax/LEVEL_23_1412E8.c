/* RAC5 role
 * Symbol: func_1412E8
 * Name: DrawAirRaceSpeedSurface
 * Kind: descriptive
 * Subsystem: Moby / AirRaceSpeedSurface
 * Confidence: high
 * Behavior: Draws one speed surface of the air race. It computes the unit
 *   side vector from the camera direction and the first axis of the surface,
 *   or takes the second axis when both directions are equal. It blends the
 *   colors of the two layers with their blend factors, using another pair of
 *   colors for a slowing surface, stores the scroll values and draws both
 *   meshes. Finally it adds to a counter and emits six particles each time the
 *   counter passes zero.
 * Evidence: func_0011D8 returns the active camera, func_08E2F8 submits one
 *   mesh with its texture, frame, offset, scale and color for a view enabled
 *   in D_001C9874, D_00363708 holds the textures of the speed surface class,
 *   and func_141BA0 receives the surface and the count 6. That the flag at the
 *   end of the record marks a slowing surface is a guess from its use, and the
 *   field names are descriptive.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x142578
 */

/* LEVEL_23.REL:0x142578 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u, v;
} Uv;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Frame;

typedef struct {
    float m[8];
    Vec3 forward;
} Camera;

typedef struct {
    int kind;
    Frame *frame;
    Uv offset;
    Uv scale;
    unsigned int color;
} Mesh;

typedef struct {
    char pad000[0x30];
    Frame lower;
    Frame upper;
    char pad090[4];
    void *vertices;
    Vec3 side;
    Uv lowerScale;
    Uv upperScale;
    Uv lowerOffset;
    Uv upperOffset;
    void *indices;
    char pad0C8[0x2C];
    float lowerScroll;
    float upperScroll;
    float lowerBlend;
    float upperBlend;
    float pending;
    char pad108[4];
    unsigned char slow;
} SurfaceState;

typedef struct {
    char pad00[0x58];
    SurfaceState *state;
} SpeedSurface;

typedef struct {
    char pad000[0x204];
    void *lowerTexture;
    void *upperTexture;
} SpeedSurfaceGlobals;

extern unsigned int D_001C9874;
extern int D_0026DA68[];
extern int D_0026DA70[];
extern int D_0026DA78[];
extern SpeedSurfaceGlobals D_00363708;

extern float fabsf(float x);
extern float sqrtf(float x);
extern Camera *func_0011D8(void);
extern int func_08E2F8(void *vertices, void *indices, void *texture, int a, int b, Mesh *mesh, unsigned int view);
extern void func_141BA0(SpeedSurface *surface, int count);

/* One-byte truth value. */
typedef struct {
    unsigned char value;
} Flag;

static inline unsigned char IsNear(float a, float b)
{
    Flag near;

    near.value = fabsf(a - b) <= 1e-05f;
    return near.value;
}

static inline unsigned char IsEqual(const Vec3 *a, const Vec3 *b)
{
    Flag equal;

    equal.value = IsNear(a->x, b->x) && IsNear(a->y, b->y) && IsNear(a->z, b->z);
    return equal.value;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Cross(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.384185791015625e-07f)) {
        float inv = 1.0f / sqrtf(len);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static inline unsigned int PackColor(int alpha, int red, int green, int blue)
{
    return (alpha << 24) | (red << 16) | (green << 8) | blue;
}

static inline unsigned int LerpColor(unsigned int a, unsigned int b, float t)
{
    float s = 1.0f - t;
    int blue = (int)((a & 0xFF) * s + (b & 0xFF) * t);
    int green = (int)(((a >> 8) & 0xFF) * s + ((b >> 8) & 0xFF) * t);
    int red = (int)(((a >> 16) & 0xFF) * s + ((b >> 16) & 0xFF) * t);
    int alpha = (int)(((a >> 24) & 0xFF) * s + ((b >> 24) & 0xFF) * t);

    return PackColor(alpha, red, green, blue);
}

static inline void Submit(void *vertices, void *indices, void *texture, Mesh *mesh)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001C9874 & (1 << view)) {
            D_0026DA68[view] = 0;
            D_0026DA70[view] = 0;
            D_0026DA78[view] = -1;
            func_08E2F8(vertices, indices, texture, 0, 0, mesh, view);
        }
    }
}

static inline void DrawMesh(void *vertices, void *indices, void *texture, Frame *frame, const Uv *offset, const Uv *scale, unsigned int color)
{
    Mesh mesh;

    mesh.kind = 0xF;
    mesh.frame = frame;
    mesh.offset = *offset;
    mesh.scale = *scale;
    mesh.color = color;
    Submit(vertices, indices, texture, &mesh);
}

void func_1412E8(SpeedSurface *surface)
{
    SurfaceState *state = surface->state;
    Camera *camera = func_0011D8();
    unsigned int lower;
    unsigned int upper;

    if (!IsEqual(&camera->forward, &state->lower.right))
        Cross(&state->side, &camera->forward, &state->lower.right);
    else
        Copy(&state->side, &state->lower.up);
    Normalize(&state->side);
    if (state->slow) {
        lower = LerpColor(0xFF0030DF, 0xFF0000FF, state->lowerBlend);
        upper = LerpColor(0x80103060, 0x80103096, state->upperBlend);
    } else {
        lower = LerpColor(0xFFFF8030, 0xFFC0C000, state->lowerBlend);
        upper = LerpColor(0x80967810, 0x80789610, state->upperBlend);
    }
    state->lowerOffset.v = state->lowerScroll;
    state->upperOffset.v = state->upperScroll;
    DrawMesh(state->vertices, state->indices, D_00363708.lowerTexture, &state->lower, &state->lowerOffset, &state->lowerScale, lower);
    DrawMesh(state->vertices, state->indices, D_00363708.upperTexture, &state->upper, &state->upperOffset, &state->upperScale, upper);
    state->pending += (0.16666667f * STEP);
    if (state->pending > 0.0f) {
        func_141BA0(surface, 6);
        state->pending -= 6.0f;
    }
}
