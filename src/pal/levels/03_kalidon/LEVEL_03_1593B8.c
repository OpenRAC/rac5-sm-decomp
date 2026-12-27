/* RAC5 role
 * Symbol: func_1593B8
 * Name: ThrowPresetEffects
 * Kind: inferred
 * Subsystem: Effects / Projectile spawn
 * Confidence: medium
 * Behavior: Throws every effect of the preset with the given index from an
 *   object. For each effect it takes the next of four sign pairs from a shared
 *   counter, builds a small random velocity in that quadrant, turns it into
 *   world space, places the start point 15 velocity steps out and one unit up,
 *   builds an orthogonal basis along the velocity and starts the effect with
 *   func_034D38 at scale 1 with the given flags. The first random value comes
 *   from rand, the following ones from a multiplicative generator. Returns
 *   nothing.
 * Evidence: D_002380B0 holds records of a count and up to four effect
 *   numbers, and D_003AE9B0 is the effect system passed to func_034D38, whose
 *   counter at 0x1204 selects one of four pairs in D_00238140. func_123F28 and
 *   func_124060 are the accepted matrix-vector products and func_125260
 *   completes a basis from a forward vector. Which object uses the presets is
 *   not established.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x15A6F0
 */

/* LEVEL_03.REL:0x15A6F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis;
    float w;
} Row;

typedef struct {
    Row row[4];
} Matrix;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Basis;

typedef struct {
    int count;
    int effects[4];
} Preset;

typedef struct {
    char pad0000[0x1204];
    unsigned int throws;
} EffectSystem;

typedef struct {
    float x, z;
} Quadrant;

extern const Preset D_002380B0[];
extern const Quadrant D_00238140[4];
extern EffectSystem D_003AE9B0;
extern int rand(void);
extern float fabsf(float value);
extern float sqrtf(float value);
extern void func_123F28(Vec3 *out, const Matrix *matrix, const Vec3 *vector);
extern void func_124060(Vec3 *out, const Matrix *matrix, const Vec3 *point);
extern void func_125260(Vec3 *right, Vec3 *up, Vec3 *forward, const Vec3 *reference, const Vec3 *fallback);
extern void func_034D38(EffectSystem *system, int effect, Vec3 *position, Vec3 *velocity, Vec3 *right, Vec3 *up, Vec3 *forward, unsigned int flags, float scale);

static __inline__ float NextRandom(float value)
{
    float quotient = (float)(int)(value * 7.826379260222893e-06f);

    return fabsf((value - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float Length(const Vec3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Normalize(Vec3 *out, const Vec3 *in)
{
    float length = Length(in);
    float inverse = 1.0f / length;

    Scale(out, in, inverse);
}

static __inline__ void BuildBasis(Basis *basis, Vec3 *direction, const Matrix *matrix)
{
    func_125260(&basis->right, &basis->up, direction, &matrix->row[1].axis, &matrix->row[0].axis);
    Copy(&basis->forward, direction);
}

void func_1593B8(const Matrix *matrix, int index, unsigned int flags)
{
    const Preset *preset = &D_002380B0[index];
    const int *effect = preset->effects;
    const int *end;
    float random = (float)rand();

    end = effect + preset->count;
    for (;;) {
        Vec3 local;
        Vec3 velocity;
        Vec3 offset;
        Vec3 position;
        Vec3 direction;
        Basis basis;
        float second;
        float third;
        const Quadrant *quadrant = &D_00238140[D_003AE9B0.throws & 3];
        int id = *effect;

        D_003AE9B0.throws++;
        local.x = (random * (1.8626454545422888e-11f * STEP) + (1.0f / 50.0f)) * quadrant->x;
        second = NextRandom(random);
        local.y = second * 5.587935e-11f + (2.0f / 25.0f);
        third = NextRandom(second);
        local.z = (third * (1.8626454545422888e-11f * STEP) + (1.0f / 50.0f)) * quadrant->z;
        func_123F28(&velocity, matrix, &local);
        offset.x = local.x * 12.5f;
        offset.y = 1.0f;
        offset.z = local.z * 12.5f;
        func_124060(&position, matrix, &offset);
        Normalize(&direction, &velocity);
        BuildBasis(&basis, &direction, matrix);
        func_034D38(&D_003AE9B0, id, &position, &velocity, &basis.right, &basis.up, &basis.forward, flags, 1.0f);
        effect++;
        if (effect == end)
            break;
        random = NextRandom(third);
    }
}
