/* RAC5 role
 * Symbol: func_19E160
 * Name: ThrowSparkBurst
 * Kind: descriptive
 * Subsystem: Effects / Sparks
 * Confidence: high
 * Behavior: Throws 32 sparks from random points on a unit sphere around an
 *   object. Each spark gets a random direction with a speed of 0.15, a random
 *   size and roll, a fixed color and one of two sprite numbers by turns.
 *   Afterwards it plays sound 6 on the object when that sound exists.
 * Evidence: Both directions come from a uniform height and a uniform angle
 *   turned into a unit vector. func_0EA508 is the common sprite particle call
 *   of the callers, func_023EB8 returns a sound record, and func_083E30 is the
 *   positional sound start with the four values of the record. The meaning of
 *   some particle arguments is taken from their ranges only.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x19F598
 */

/* LEVEL_04.REL:0x19F598 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Object;

typedef struct {
    char pad_00[0x14];
    float params_14[4];
} Sound;

typedef struct Voice Voice;


extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_0EA508(int blend, Vec3 *position, Vec3 *velocity, float size, float growth, float life, float fade,
                        float roll, float spin, unsigned int color, float alpha, int layer, int kind, float drag,
                        int a, int b, int c, unsigned int tint);
extern unsigned int func_023EB8(unsigned int index);
extern void func_083E30(Object *object, Sound *sound, Voice **handle, int loop, int a, int b, unsigned char priority,
                        int c, float volume, float pitch, float range_lo, float range_hi);

static __inline__ float RandomRange(float lo, float hi)
{
    float span = hi - lo;

    return (float)rand() * 4.6566129e-10f * span + lo;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Add(Vec3 *v, Vec3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static __inline__ void Multiply(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    out->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f) {
        sine = -sine;
    }
    radius = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

void func_19E160(Object *object)
{
    Vec3 position;
    Vec3 velocity;
    Sound *sound;
    unsigned int i;

    for (i = 0; i < 32; i++) {
        float drag;
        float roll;
        float spin;
        float size;
        unsigned int tint = 0xFFFFFFFF;

        RandomDirection(&position);
        Add(&position, &object->pos_30);
        RandomDirection(&velocity);
        Multiply(&velocity, 0.18f);
        drag = RandomRange(0.0f, -0.0f);
        roll = RandomRange((0.20000002f * STEP), -(0.20000002f * STEP));
        spin = RandomRange(0.0f, -0.0f);
        size = RandomRange(0.25f, -0.25f);
        func_0EA508(0, &position, &velocity, size, (0.01f * STEP * STEP), 25.000498f, 12.500249f, roll, spin, 0x5599CC99, 1.0f, 1,
                    (i & 1) ? 0x28 : 0x29, drag, 1, 1, 0, tint);
    }
    sound = (Sound *)func_023EB8(6);
    if (sound != 0) {
        func_083E30(object, sound, 0, 0, 0, 0, 0, 1, sound->params_14[0], sound->params_14[1], sound->params_14[2],
                    sound->params_14[3]);
    }
}
