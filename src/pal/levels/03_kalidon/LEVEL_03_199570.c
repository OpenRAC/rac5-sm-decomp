/* RAC5 role
 * Symbol: func_199570
 * Name: UpdateConeSparkEmitter
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Reads the age stored in an object. On one step out of sixteen of
 *   the age times 100 it places a small colored particle at a random point of
 *   a unit sphere 0.75 above the object. In every call it copies the object's
 *   matrix, moves its position a quarter of a unit along the second axis and
 *   draws one cone effect there, with a radius of 1.5 times the length of the
 *   third axis.
 * Evidence: rand, cosf and sqrtf build a uniform point on a sphere;
 *   func_0E4A30 receives the position, the texture D_00230D68 and a color, and
 *   func_0E2100 receives the effect record with the definition D_003B1F30. The
 *   meaning of D_0022169C, stored as the first key word, is not known.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x19AA70
 */

/* LEVEL_03.REL:0x19AA70 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float f[16];
} Matrix;

typedef struct {
    Matrix *matrix;
    float angle;
    float radius;
    char *definition;
} ConeEffect;

typedef union {
    Vec3 position;
    ConeEffect effect;
} Scratch;

typedef struct {
    float f[16];
    char pad40[0x30];
    float age;
} Object;

extern char D_00230D68[];
extern char D_003B1F30[];
extern float D_0022169C;
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int func_203908(float value);
extern void func_0E4A30(int blend, void *position, char *texture, float size, float growth, float width, float height,
                        float spin, float f5, unsigned int color, float f6, int kind, int mode, float f7,
                        int d, int e, int f, unsigned int tint);
extern void func_0E2100(unsigned int *key, ConeEffect *effect, int count, float a, float b);

static __inline__ float RandRange(float low, float span)
{
    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

static __inline__ void Add(Vec3 *v, const Vec3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static __inline__ void CopyMatrix(float *out, const float *in)
{
    out[8] = in[8];
    out[9] = in[9];
    out[10] = in[10];
    out[11] = in[11];
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
    out[4] = in[4];
    out[5] = in[5];
    out[6] = in[6];
    out[7] = in[7];
    out[12] = in[12];
    out[13] = in[13];
    out[14] = in[14];
    out[15] = in[15];
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float angle, cosine, sine, radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static __inline__ void DrawCone(unsigned int *key, ConeEffect *effect)
{
    func_0E2100(key, effect, 1, 0.0f, 0.0f);
}

void func_199570(Object *object)
{
    Scratch scratch;
    Matrix matrix;
    unsigned int key[2];

    if ((func_203908(100.0f * object->age) & 0xF) == 0) {
        float size, spin;

        RandomDirection(&scratch.position);
        Add(&scratch.position, (Vec3 *)&object->f[12]);
        scratch.position.y += 0.75f;
        size = RandRange(0.019999999552965164f, 0.07999999821186066f);
        spin = RandRange(-0.009999999776482582f, 0.019999999552965164f) * (1.0f / 25.0f) * 60.0f;
        func_0E4A30(0, &scratch.position, D_00230D68, size, (0.0003000000142492354f * STEP * STEP), 25.0f, 25.0f, spin, 0.0f,
                    0xFFF8EEC7, 1.0f, 1, 0x27, 0.0f, 0, 1, 0, 0xFFFFFFFF);
    }
    CopyMatrix(matrix.f, object->f);
    matrix.f[12] += matrix.f[4] * 0.25f;
    matrix.f[13] += matrix.f[5] * 0.25f;
    matrix.f[14] += matrix.f[6] * 0.25f;
    scratch.effect.angle = 0.0872664675116539f;
    scratch.effect.definition = D_003B1F30;
    scratch.effect.matrix = &matrix;
    scratch.effect.radius = Length(&object->f[8]) * 1.5f;
    key[1] = 0;
    key[0] = (int)D_0022169C;
    DrawCone(key, &scratch.effect);
}
