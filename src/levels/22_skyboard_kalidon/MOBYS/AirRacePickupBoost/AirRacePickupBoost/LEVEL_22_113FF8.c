/* RAC5 role
 * Symbol: func_113FF8
 * Name: DrawPickupGlow
 * Kind: descriptive
 * Subsystem: Skyboard / Pickups
 * Confidence: medium
 * Behavior: Draws the two glow quads of a pickup of the skyboard races. When
 *   the flag is set it builds an axis system from the pickup to the camera and
 *   stores two frames, the lower one with sides of length 5 and the upper one
 *   with sides of length 4 moved 0.2 towards the camera. In mode 2 both shrink
 *   linearly while the timer runs to 7.5. It then mixes a pulsing color for
 *   each quad from a sine of its phase with a period of 64.8, fades the alpha
 *   out between the distances 9216 and 16384, and draws the shared mesh with
 *   both frames.
 * Evidence: func_000F48 is the accepted camera getter, func_113B60 clears
 *   the unused entries and func_1150B0 fills the texture coordinates of the 60
 *   vertices at state 0x5C, func_089630 is DRAW_AllocNextMesh, and the mesh
 *   record is the one of the accepted LEVEL_22:0x117F90. The accepted
 *   LEVEL_22:0x1151B0 calls this body with the actor.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x113FF8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x113FF8 */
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
    char pad00[0x30];
    Vec3 position;
} Camera;

typedef struct {
    int kind;
    Frame *frame;
    Uv offset;
    Uv scale;
    unsigned int color;
} Mesh;

typedef struct {
    char pad000[0x5C];
    void *vertices;
    char pad060[0x3C];
    Frame lower;
    Frame upper;
    char pad0FC[4];
    float upperPhase;
    float lowerPhase;
    char pad108[5];
    unsigned char facesCamera;
    char pad10E[0xA];
    float distance;
} GlowState;

typedef struct {
    Vec3 right;
    char pad0C[0x24];
    Vec3 position;
    char pad3C[9];
    unsigned char mode;
    char pad46[0x12];
    GlowState *state;
    char pad5C[0x14];
    float taken;
} Pickup;

typedef struct {
    char pad000[0x358];
    void *lowerTexture;
    void *upperTexture;
    void *indices;
} PickupGlobals;

extern unsigned int D_001557F4;
extern const Uv D_00166448;
extern const Uv D_00166450;
extern int D_001F21E8[];
extern int D_001F21F0[];
extern int D_001F21F8[];
extern PickupGlobals D_002E7480;

extern float sinf(float x);
extern float sqrtf(float x);
extern unsigned int func_14A630(float value);
extern Camera *func_000F48(void);
extern int func_089630(void *vertices, void *indices, void *texture, int a, int b, Mesh *mesh, unsigned int view);
extern void func_113B60(Pickup *pickup);
extern void func_1150B0(Pickup *pickup);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *v, const Vec3 *delta, float k)
{
    v->x += delta->x * k;
    v->y += delta->y * k;
    v->z += delta->z * k;
}

static __inline__ void Cross(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float k = length / Sqrt(square);

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float length = sqrtf(square);
        float k = 1.0f / length;

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static __inline__ void WithLength(Vec3 *out, const Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float k = length / Sqrt(square);

        out->x = k * v->x;
        out->y = k * v->y;
        out->z = k * v->z;
    }
}

static __inline__ unsigned int PackColor(int alpha, int red, int green, int blue)
{
    return (alpha << 24) | (red << 16) | (green << 8) | blue;
}

static __inline__ unsigned int LerpColor(unsigned int a, unsigned int b, float t)
{
    float s = 1.0f - t;
    int blue = (int)((a & 0xFF) * s + (b & 0xFF) * t);
    int green = (int)(((a >> 8) & 0xFF) * s + ((b >> 8) & 0xFF) * t);
    int red = (int)(((a >> 16) & 0xFF) * s + ((b >> 16) & 0xFF) * t);
    int alpha = (int)(((a >> 24) & 0xFF) * s + ((b >> 24) & 0xFF) * t);

    return PackColor(alpha, red, green, blue);
}

static __inline__ unsigned int FadeColor(unsigned int color, float fade)
{
    unsigned int alpha = (color >> 24) & 0xFF;

    color &= 0xFFFFFF;
    return color | (func_14A630((float)alpha * fade) << 24);
}

static __inline__ void Submit(void *vertices, void *indices, void *texture, Mesh *mesh)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001557F4 & (1 << view)) {
            D_001F21E8[view] = 0;
            D_001F21F0[view] = 0;
            D_001F21F8[view] = -1;
            func_089630(vertices, indices, texture, 0, 0, mesh, view);
        }
    }
}

static __inline__ void DrawMesh(void *vertices, void *indices, void *texture, Frame *frame, unsigned int color)
{
    Mesh mesh;

    mesh.kind = 0xF;
    mesh.frame = frame;
    mesh.offset = D_00166450;
    mesh.scale = D_00166448;
    mesh.color = color;
    Submit(vertices, indices, texture, &mesh);
}

void func_113FF8(Pickup *pickup)
{
    GlowState *state = pickup->state;
    float pulse;
    float fade;
    unsigned int color;

    if (state->facesCamera) {
        Camera *camera = func_000F48();

        if (camera == 0)
            return;
        Subtract(&state->lower.up, &camera->position, &pickup->position);
        Normalize(&state->lower.up);
        Cross(&state->lower.forward, &pickup->right, &state->lower.up);
        Cross(&state->lower.right, &state->lower.up, &state->lower.forward);
        SetLength(&state->lower.forward, 5.0f);
        SetLength(&state->lower.right, 5.0f);
        Copy(&state->lower.position, &pickup->position);
        WithLength(&state->upper.forward, &state->lower.forward, 4.0f);
        WithLength(&state->upper.right, &state->lower.right, 4.0f);
        Copy(&state->upper.up, &state->lower.up);
        Copy(&state->upper.position, &state->lower.position);
        AddScaled(&state->upper.position, &state->upper.up, 0.2f);
    }
    if (pickup->mode == 2) {
        float left = (7.5f - pickup->taken) / 7.5f;

        SetLength(&state->lower.forward, left * 5.0f);
        SetLength(&state->lower.right, left * 5.0f);
        SetLength(&state->upper.forward, left * 4.0f);
        SetLength(&state->upper.right, left * 4.0f);
    }
    pulse = sinf(state->lowerPhase * 6.2831855f / 64.8f) * 0.5f + 0.5f;
    color = LerpColor(0xFF404040, 0xFF404040, pulse);
    fade = 1.0f;
    if (state->distance > 9216.0f)
        fade = (16384.0f - state->distance) / 7168.0f;
    color = FadeColor(color, fade);
    func_113B60(pickup);
    func_1150B0(pickup);
    DrawMesh(state->vertices, D_002E7480.indices, D_002E7480.lowerTexture, &state->lower, color);
    pulse = sinf(state->upperPhase * 6.2831855f / 64.8f) * 0.5f + 0.5f;
    color = FadeColor(LerpColor(0xA0A0FFFF, 0xCCDDFFFF, pulse), fade);
    DrawMesh(state->vertices, D_002E7480.indices, D_002E7480.upperTexture, &state->upper, color);
}
