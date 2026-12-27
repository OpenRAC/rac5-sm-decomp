/* RAC5 role
 * Symbol: func_158710
 * Name: RandomizeParticleMotion
 * Kind: inferred
 * Subsystem: Level objects
 * Confidence: medium
 * Behavior: Chooses a random frame and rate and scales a random direction.
 * Evidence: The frame uses RandMod with a limit of five. Scale3 applies the
 *   random magnitude. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x159A28
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad00[0x30];
    float v[3];
    char pad3C[0x68 - 0x3C];
    float f68;
    short s6C;
} State;

typedef struct {
    char pad00[0x54];
    State *state;
} Obj;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void Scale3(float *v, float k)
{
    v[0] = v[0] * k;
    v[1] = v[1] * k;
    v[2] = v[2] * k;
}

static __inline__ int RandMod(int n)
{
    return rand() % n;
}

void func_158710(Obj *obj)
{
    State *st;
    float phi;
    float c;
    float s;
    float t;
    float r;
    float *v;
    float half;

    st = obj->state;
    v = st->v;
    st->f68 = (float)rand() * 4.656612873077393e-10f * (0.023333333432674408f * STEP) + (0.010000000707805157f * STEP);
    st->s6C = RandMod(5) + 7;
    v[2] = (float)rand() * 9.313225746154785e-10f - 1.0f;
    phi = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    c = cosf(phi);
    s = sqrtf(1.0f - c * c);
    if (phi < 0.0f)
        s = -s;
    t = sqrtf(1.0f - v[2] * v[2]);
    v[0] = c * t;
    v[1] = s * t;
    half = 0.5f;
    r = (float)rand() * 4.656612873077393e-10f * half;
    Scale3(v, r);
}
