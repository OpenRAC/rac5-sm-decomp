/* RAC5 role
 * Symbol: func_182938
 * Name: AimEffectAtTarget
 * Kind: descriptive
 * Subsystem: Effects / Aimed effect
 * Confidence: medium
 * Behavior: Takes an owner, a point and a target point. Creates an effect
 *   object through func_1847F8, places it at the point and turns its forward
 *   axis towards the target with a basis completed from the reference vector
 *   D_00206D88. Copies the point into the effect state, sets its interval to
 *   one sixth, gives the 150 particles of its bank in D_00383788 a lifetime of
 *   2, stores the distance to the target, sets state 6 and returns the object.
 * Evidence: func_1847F8 creates the object and chooses the bank number at
 *   offset 0x58 of its state. LEVEL_05:0x187E68 calls this function with its
 *   own position and a point. The meaning of state 6 and of the particle field
 *   at 0x3C is inferred from use.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x182938; one complete USA placement
 */

/* LEVEL_05.REL:0x182938 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Matrix {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 w;
} Matrix;

typedef struct EffectState {
    Vec3 origin;
    char pad0C[0x44];
    float interval;
    char pad54[4];
    unsigned char bank;
} EffectState;

typedef struct Effect {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0x12];
    EffectState *effect;
    char pad5C[0x14];
    float distance;
} Effect;

typedef struct Particle {
    char pad00[0x3C];
    float lifetime;
    char pad40[8];
} Particle;

extern Vec3 D_00206D88;
extern Particle D_00383788[][150];

extern float sqrtf(float x);
extern Effect *func_1847F8(void *owner);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Sub(Vec4 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.384185791015625e-07f)) {
        float inv;

        len = Sqrt(len);
        inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static inline void AimBasis(Matrix *m, const Vec3 *target, const Vec4 *up)
{
    Sub(&m->z, target, &m->w);
    Normalize(&m->z);
    m->z.w = 0.0f;
    Cross(&m->x, up, &m->z);
    m->x.w = 0.0f;
    Normalize(&m->x);
    Cross(&m->y, &m->z, &m->x);
}

static inline void SetAffine(Matrix *m)
{
    m->w.w = 1.0f;
    m->x.w = 0.0f;
    m->y.w = 0.0f;
    m->z.w = 0.0f;
}

static inline float Distance(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return Sqrt(dx * dx + dy * dy + dz * dz);
}

Effect *func_182938(void *owner, const Vec3 *position, const Vec3 *target)
{
    Effect *o = func_1847F8(owner);
    EffectState *effect = o->effect;
    Particle *particles;
    unsigned int i;

    Copy((Vec3 *)&o->matrix.w, position);
    AimBasis(&o->matrix, target, (Vec4 *)&D_00206D88);
    SetAffine(&o->matrix);
    Copy(&effect->origin, (Vec3 *)&o->matrix.w);
    effect->interval = 1.0f / 6.0f;
    particles = D_00383788[effect->bank];
    for (i = 0; i < 150; i++)
        particles[i].lifetime = 2.0f;
    o->distance = Distance(target, position);
    o->state = 6;
    return o;
}
