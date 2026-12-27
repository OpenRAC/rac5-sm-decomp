/* RAC5 role
 * Symbol: func_135518
 * Name: DrawRotatingGlow
 * Kind: descriptive
 * Subsystem: Effects / Sprites
 * Confidence: high
 * Behavior: Draws nothing while the strength of the object is zero.
 *   Otherwise it places a point in the space of the object, draws an outer and
 *   an inner sprite there in each of the two enabled views, with a size that
 *   varies at random with the strength and with opposite rotation angles, and
 *   advances the shared angle by about half a radian, wrapping it at pi.
 * Evidence: func_104E88 transforms the offset by the object matrix,
 *   func_08A358 returns the frame of a view, D_001A55C4 is the mask of enabled
 *   views and D_001BE7A8 keeps the angle between frames. The class of the
 *   object is not known.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x1367A8
 */

/* LEVEL_19.REL:0x1367A8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 rows[4];
} Matrix;

typedef struct {
    char pad_00[0x40];
    float strength;
} State;

typedef struct {
    Matrix matrix;
    char pad_40[0x18];
    State *state;
} Object;

typedef struct Frame Frame;

extern Vec4 D_001BE790;
extern unsigned int D_001BE7A0;
extern unsigned int D_001BE7A4;
extern float D_001BE7A8;
extern unsigned int D_001A55C4;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_104E88(Vec4 *out, Matrix *matrix, Vec4 *in);
extern Frame *func_08A358(int view, int second);
extern void func_08C048(Frame *frame, Vec4 *position, unsigned int flags, float width, float height, unsigned int color, float cosine, float sine, int mode);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float span = high - low;

    return low + span * RandomUnit();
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

static __inline__ void DrawSprite(Vec4 *position, unsigned int flags, unsigned int color, int mode, float width, float height, float angle)
{
    unsigned int i;
    float sine;
    float cosine;

    SinCos(angle, &sine, &cosine);
    for (i = 0; i < 2; i++) {
        if (D_001A55C4 & (1 << i))
            func_08C048(func_08A358(i, 0), position, flags, width, height, color, cosine, sine, mode);
    }
}

void func_135518(Object *object)
{
    State *state = object->state;
    Vec4 position;
    float low;
    float inner;
    float outer;

    if (state->strength == 0.0f)
        return;
    func_104E88(&position, &object->matrix, &D_001BE790);
    low = state->strength * 0.1f;
    inner = RandomRange(low, low + 0.1f);
    outer = inner + 0.4f;
    D_001A55C4 = 0xFFFFFFFF;
    DrawSprite(&position, D_001BE7A0, 0x800040FF, 0, outer, outer, D_001BE7A8);
    DrawSprite(&position, D_001BE7A4, 0xFFFFFFFF, 0, inner, inner, -D_001BE7A8);
    D_001BE7A8 += RandomRange(-(0.10000001f * STEP), (0.10000001f * STEP)) + (0.5f * STEP);
    if (D_001BE7A8 > 3.1415927f)
        D_001BE7A8 = -3.1415927f;
}
