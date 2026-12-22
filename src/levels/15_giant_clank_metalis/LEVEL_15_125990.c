/* RAC5 role
 * Symbol: func_125990
 * Name: EmitRingParticles
 * Kind: descriptive
 * Subsystem: Particles
 * Confidence: high
 * Behavior: Emits several rings of particles from an emitter's source
 *   object. Each ring gets a random axis direction, limited by a setting of
 *   the emitter configuration and combined with the source orientation. The
 *   particles of a ring are spread evenly around that axis with a random
 *   jitter per particle, and each record receives the source position, two
 *   direction vectors, one of two colors picked at random and the
 *   configuration. The first field starts at one minus the start value times
 *   the configured rate and drops by a fixed step per ring. New records are
 *   requested whenever the current batch is used up, and the function stops
 *   when none is given.
 * Evidence: func_07B5A8 is PAR_Emit, func_0EBEC0 is VEC_LookAtUpLeft and
 *   func_0ED250 rotates two vectors by a sine and a cosine; func_0E6738 writes
 *   a random unit direction. The random sequence is the 16807 multiplicative
 *   generator computed in floats, seeded with rand.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x125990, LEVEL_21.REL + 0x125990; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x125990 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 row[3];
} Matrix3;

typedef struct {
    Matrix3 basis;
    Vec3 pos;
} Transform;

typedef struct {
    char pad00[0x28];
    int perRing;
    float jitter;
    float tilt;
    float rate;
} Config;

typedef struct {
    float age;
    Vec3 origin;
    Vec3 up;
    Vec3 left;
    unsigned int color;
    Config *config;
} Particle;

typedef struct {
    Transform *source;
    Config *config;
} Emitter;

extern float cosf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern Particle *func_07B5A8(int *got, void *pool, int want);
extern void func_0E6738(Vec3 *out, float angle, float length, float a, float b);
extern void func_0EBEC0(Vec3 *up, Vec3 *left, const Vec3 *dir);
extern void func_0EC7A8(Matrix3 *out, const Matrix3 *a, const Matrix3 *b);
extern void func_0ED250(Vec3 *up, Vec3 *left, const Vec3 *a, const Vec3 *b, float s, float c);

static inline float NextRandom(float seed)
{
    float t = (float)(int)(seed * 7.826379e-06f);

    return __builtin_fabsf((seed - t * 127773.0f) * 16807.0f - t * 2836.0f);
}

static inline void RandomDirection(Vec3 *out, float low, float high)
{
    float r = (float)rand();

    func_0E6738(out, low, high, r, NextRandom(r));
}

static inline float WrapAngle(float a)
{
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    return a;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void SinCos(float a, float *s, float *c)
{
    float sq;

    *c = cosf(a);
    sq = 1.0f - *c * *c;
    *s = sqrtf(sq);
    if (a < 0.0f)
        *s = -*s;
}

static inline void LookAt(Matrix3 *m)
{
    func_0EBEC0(&m->row[0], &m->row[1], &m->row[2]);
}

static inline void RotateLeft(Matrix3 *out, const Matrix3 *m, float a)
{
    float s, c;

    SinCos(a, &s, &c);
    func_0ED250(&out->row[0], &out->row[1], &m->row[0], &m->row[1], s, c);
    Copy(&out->row[2], &m->row[2]);
}

void func_125990(void *pool, Emitter *emitter, int rings, float start, float step)
{
    Transform tilt;
    Transform frame;
    int got;
    Config *config = emitter->config;
    int perRing = config->perRing;
    int left = rings * perRing;
    Particle *p;
    Particle *end;
    float low, range, delta, rate, drop, age, seed;
    int i, j;

    p = func_07B5A8(&got, pool, left);
    if (got == 0)
        return;
    left -= got;
    end = p + got;
    low = -config->jitter;
    delta = 1.0f / (float)perRing * 6.2831855f;
    range = config->jitter * 9.3132257e-10f;
    rate = config->rate;
    drop = step * rate;
    seed = (float)rand();
    age = 1.0f - start * rate;
    for (i = 0; i < rings; i++) {
        float angle = seed * 2.9258362e-09f + -3.1415927f;

        seed = NextRandom(seed);
        RandomDirection(&frame.basis.row[2], config->tilt, 1.0f);
        LookAt(&frame.basis);
        func_0EC7A8(&tilt.basis, &frame.basis, &emitter->source->basis);
        for (j = 0; j < perRing; j++) {
            unsigned int color;
            float a;
            float next;

            if (p == end) {
                p = func_07B5A8(&got, pool, left);
                if (got == 0)
                    return;
                left -= got;
                end = p + got;
            }
            next = NextRandom(seed);
            color = seed < 1073741824.0f ? 0x11000A00 : 0x66000A00;
            a = WrapAngle(angle + (low + range * next));
            RotateLeft(&frame.basis, &tilt.basis, a);
            angle += delta;
            seed = next;
            p->age = age;
            p->origin = emitter->source->pos;
            p->up = frame.basis.row[0];
            p->left = frame.basis.row[1];
            p->color = color;
            p->config = config;
            p++;
        }
        age -= drop;
    }
}
