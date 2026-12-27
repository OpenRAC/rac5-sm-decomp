/* RAC5 role
 * Symbol: func_14FBD8
 * Name: DrawTurningGlow
 * Kind: descriptive
 * Subsystem: Effects / Glow sprites
 * Confidence: high
 * Behavior: Mesh callback that does nothing while the charge of the object
 *   is 0. Otherwise it transforms the fixed point D_002072C0 by the object
 *   matrix and draws two sprites there for each view enabled in D_001F6474,
 *   which it sets to all ones before. The base size is a tenth of the charge
 *   plus a random part up to 0.1; the first sprite is 0.4 larger. The first is
 *   turned by the angle D_002072D8 and the second by its negative. The angle
 *   then grows by 0.48 to 0.72 and wraps from pi to minus pi.
 * Evidence: The setup at LEVEL_01:0x14DF58 stores this address as a callback
 *   and puts texture numbers in the material words D_002072D0 and D_002072D4.
 *   func_099328 is DRAW_GetRenderContext and func_09B4A8 receives a point, a
 *   material, two sizes, a color and a cosine and sine pair. Which object owns
 *   the effect is not established.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x150EF0
 */

/* LEVEL_01.REL:0x150EF0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    char pad_00[0x40];
    float charge_40;
} State;

typedef struct {
    Matrix matrix_00;
    char pad_40[0x18];
    State *state_58;
} Object;

extern Vec3 D_002072C0;
extern unsigned int D_002072D0;
extern unsigned int D_002072D4;
extern float D_002072D8;
extern unsigned int D_001F6474;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_126100(Vec4 *out, Matrix *m, Vec3 *v);
extern int func_099328(unsigned int view, int second);
extern void func_09B4A8(int context, Vec4 *point, unsigned int material, float width, float height,
                        unsigned int color, float cosine, float sine, int mode);

static __inline__ float RandomFloat(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomFloat();
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

static __inline__ void DrawInViews(Vec4 *point, unsigned int material, unsigned int color, float size, float cosine,
                                   float sine)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (D_001F6474 & (1 << i))
            func_09B4A8(func_099328(i, 0), point, material, size, size, color, cosine, sine, 0);
    }
}

static __inline__ void DrawTurned(Vec4 *point, unsigned int material, unsigned int color, float size, float angle)
{
    float s;
    float c;

    SinCos(angle, &s, &c);
    DrawInViews(point, material, color, size, c, s);
}

void func_14FBD8(Object *o)
{
    State *state = o->state_58;
    Vec4 point;
    float least;
    float size;

    if (state->charge_40 == 0.0f)
        return;
    func_126100(&point, &o->matrix_00, &D_002072C0);
    least = state->charge_40 * 0.1f;
    size = RandomRange(least, least + 0.1f);
    D_001F6474 = 0xFFFFFFFF;
    DrawTurned(&point, D_002072D0, 0x800040FF, size + 0.4f, D_002072D8);
    DrawTurned(&point, D_002072D4, 0xFFFFFFFF, size, -D_002072D8);
    D_002072D8 += RandomRange(-(0.10000001f * STEP), (0.10000001f * STEP)) + (0.5f * STEP);
    if (D_002072D8 > 3.1415927f)
        D_002072D8 = -3.1415927f;
}
