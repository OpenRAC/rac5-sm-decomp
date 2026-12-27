/* RAC5 role
 * Symbol: func_15E308
 * Name: EmitChargeBursts
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Emits two bursts of particles from a point stored in the object
 *   state, each with as many particles as the third parameter says. Every
 *   particle gets a random size below a limit that grows with the charge, a
 *   random life of 45 to 59 and a random direction in the half space opposite
 *   to the third basis row, scaled to a random speed. The second burst uses
 *   another texture, takes one of two colors depending on a state byte, and
 *   three times in ten starts at a displaced point with a different kind.
 *   Without a basis nothing is emitted. The last argument, 4 in the known
 *   caller, is not read.
 * Evidence: func_0D1E40 receives the point, the velocity, size, life and
 *   color of each particle; its remaining arguments are constants whose
 *   meaning is not established. The random numbers are rand scaled by 2 to the
 *   power -31. The charge is the float at +0x144 of the state, multiplied and
 *   divided by 170.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x15F628
 */

/* LEVEL_18.REL:0x15F628 */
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
    Vec4 right;
    Vec4 up;
    Vec4 forward;
} Basis;

typedef struct {
    char pad00[0x144];
    float charge;
    Vec3 origin;
    char pad154[5];
    unsigned char overloaded;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Object;

typedef struct {
    unsigned char value;
} Flag;

extern const float D_002E55C8;
extern const float D_002E55CC;

extern int rand(void);
extern float sqrtf(float x);
extern void func_0D1E40(int a, const Vec3 *at, const Vec3 *velocity, float size, float growth, float life, float gravity, float curve, float drag, float weight,
                        unsigned int color, int kind, int texture, int e, int f, int g, int h);

static __inline__ float Random(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomBetween(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static __inline__ int RandomInt(int low, int range)
{
    return low + rand() % range;
}

static __inline__ Flag Chance(float limit)
{
    Flag hit;

    hit.value = rand() * 4.656612207016929e-10f <= limit;
    return hit;
}

static __inline__ void Clear(Vec3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void AddScaled(Vec3 *v, const Vec4 *axis, float s)
{
    v->x += axis->x * s;
    v->y += axis->y * s;
    v->z += axis->z * s;
}

static __inline__ void SetLength(Vec3 *v, float wanted)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    length = sqrtf(square);
    scale = wanted / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scatter(Vec3 *v, const Basis *basis)
{
    AddScaled(v, &basis->forward, -Random());
    AddScaled(v, &basis->right, RandomBetween(-1.0f, 1.0f));
    AddScaled(v, &basis->up, Random());
}

void func_15E308(Object *object, const Basis *basis, unsigned int count, int unused)
{
    State *state = object->state;
    Vec3 velocity;
    float high;
    unsigned int i;
    unsigned int k;

    high = state->charge * 1.7999999523162842f / 170.0f + 2.200000047683716f;
    for (i = 0; i < count; i++) {
        float size = RandomBetween(high - 1.0f, high);
        int life = RandomInt(37, 13);
        float speed = RandomBetween(25.0f, 35.0f) * (1.0f / 25.0f);

        Clear(&velocity);
        if (basis == 0)
            continue;
        Scatter(&velocity, basis);
        SetLength(&velocity, speed);
        func_0D1E40(0, &state->origin, &velocity, size, (0.013333335518836975f * STEP * STEP), (unsigned int)life, 8.3335f,
                    Chance(0.5f).value * -(0.10000000894069672f * STEP) != 0.0f ? -1.0f : 1.0f, -0.036f, D_002E55C8,
                    0xFFFFFFC0, 1, 0x25, 0, 1, 0, 1);
    }
    high = state->charge * 2.0f / 170.0f + 5.0f;
    for (k = 0; k < count; k++) {
        float size = RandomBetween(high - 1.0f, high);
        int life = RandomInt(37, 13);
        float speed = RandomBetween(0.009999999776482582f, 20.0f) * (1.0f / 25.0f);
        unsigned int color;
        Vec3 at;

        Clear(&velocity);
        if (basis == 0)
            continue;
        Scatter(&velocity, basis);
        SetLength(&velocity, speed);
        color = state->overloaded == 0 ? 0x20202050 : 0x428410;
        if (Chance(0.30000001192092896f).value) {
            Add(&at, &state->origin, &velocity);
            func_0D1E40(0, &at, &velocity, size, 0.0128f, (unsigned int)life, 25.000498f, -0.036f, (0.10000000894069672f * STEP), D_002E55CC,
                        0x20202020, 5, 0x10, 0, 1, 0, 1);
        } else {
            func_0D1E40(0, &state->origin, &velocity, size, 0.0128f, (unsigned int)life, 25.000498f, -0.036f, (0.10000000894069672f * STEP), D_002E55CC,
                        color, 1, 0x10, 0, 1, 0, 1);
        }
    }
}
