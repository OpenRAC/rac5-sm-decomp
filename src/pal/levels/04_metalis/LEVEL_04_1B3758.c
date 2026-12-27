/* RAC5 role
 * Symbol: func_1B3758
 * Name: DeactivateShieldCharger
 * Kind: descriptive
 * Subsystem: Shield charger / Deactivation
 * Confidence: high
 * Behavior: Deactivation of a ShieldCharger. Emits 100 sparks that start one
 *   unit away from the object in random directions, each with a random size
 *   and a random duration between 15 and 30, then calls func_03DB90, resets
 *   the four effect slots of the state and releases the handle stored at the
 *   end of the state, if any.
 * Evidence: The class callback table names ShieldCharger::deactivate. The
 *   direction comes from rand, cosf and sqrtf as a uniform point on the unit
 *   sphere, and func_0EB110 receives the start point, the direction and the
 *   color word of the state. What the handle passed to func_083F98 stands for
 *   is not known.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1B4BC8
 */

/* LEVEL_04.REL:0x1B4BC8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct State {
    char pad_00[4];
    char slots[4][0x28];
    char pad_A4[0xFC8];
    int w106C;
    char pad_1070[0xC];
    int w107C;
} State;

typedef struct Obj {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x1C];
    State *st;
} Obj;

extern int D_00222370;
extern float D_003B2124;

extern float sqrtf(float x);
extern float cosf(float x);
extern int rand(void);
extern void func_0EB110(int profile, float *start, float *end, float endSize, float startSize, float speed,
                        float duration, float fade, int color, int flipX, int flipY, float scale);
extern void func_03DB90(void);
extern void func_09A718(char *slot);
extern void func_083F98(int h);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Range(float low, float size)
{
    return (float)rand() * 4.656613e-10f * size + low;
}

static inline void Add(float *out, float *a, float *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

static inline void RandomDirection(float *out)
{
    float angle;
    float c;
    float s;
    float r;

    out[2] = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-9f - 3.1415927f;
    c = cosf(angle);
    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    r = Sqrt(1.0f - out[2] * out[2]);
    out[0] = c * r;
    out[1] = s * r;
}

void func_1B3758(Obj *o)
{
    State *st = o->st;
    float p[3];
    float v[3];
    float size;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 100; i++) {
        RandomDirection(v);
        Add(p, v, o->pos);
        size = Range(0.01f, 0.09f);
        func_0EB110(D_00222370, p, v, size, 0.0f, (0.003f * STEP * STEP), Range(12.5f, 12.5f), 1.0f, st->w106C, 0, 0, D_003B2124);
    }
    func_03DB90();
    for (j = 0; j < 4; j++)
        func_09A718(st->slots[j]);
    if (st->w107C != 0) {
        func_083F98(st->w107C);
        st->w107C = 0;
    }
}
