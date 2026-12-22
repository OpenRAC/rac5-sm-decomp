/* RAC5 role
 * Symbol: func_1053E0
 * Name: EmitParticlesAlongLine
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Emits a given number of particles at random points of a line
 *   segment. Gets the particles in batches from the pool, and fills each one
 *   with texture, zero age and random life, angle, size, growth, spin, drag,
 *   alpha and bounce from the ranges of the configuration and its style. The
 *   velocity points to one or the other side of the segment with a random
 *   speed, plus a random lift upward. Stops when the count is reached or the
 *   pool gives no more particles.
 * Evidence: func_099608 is the accepted PAR_Emit(int *, int, int) and
 *   returns records of 0x48 bytes. The side direction is the cross product of
 *   the given up vector and the unit line direction, and the sign comes from
 *   one bit of rand. The names of the ranges are inferred from their use and
 *   order.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1053E0; one complete USA placement
 */

/* LEVEL_07.REL:0x1053E0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int texture;
    Vec3 pos;
    Vec3 vel;
    int age;
    float rate;
    float angle;
    float size;
    float growth;
    float gravity;
    float spin;
    float drag;
    float alpha;
    int blend;
    float bounce;
} Particle;

typedef struct {
    float sizeMin;
    float sizeMax;
    float growthMin;
    float growthMax;
    float lifeMin;
    float lifeMax;
    float speedMin;
    float speedMax;
    float gravity;
    float spinMax;
    union {
        int texture;
        unsigned char bytes[4];
    } look;
} Style;

typedef struct {
    float dragMin;
    float dragMax;
    float alphaMin;
    float alphaMax;
    float bounceMin;
    float bounceMax;
    float liftMin;
    float liftMax;
    Style *style;
} Config;

extern float sqrtf(float x);
extern int rand(void);
extern Particle *func_099608(int *count, int pool, int wanted);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Random01(void)
{
    return (float)rand() * 4.656613e-10f;
}

static inline float Range(float low, float high)
{
    float size = high - low;

    return low + size * Random01();
}

static inline void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Scale(Vec3 *out, Vec3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

void func_1053E0(int pool, int count, Config *config, Vec3 *start, Vec3 *end, Vec3 *up)
{
    Vec3 unit;
    Vec3 line;
    Vec3 side;
    int got;
    Style *style = config->style;
    Particle *first;
    Particle *last;
    Particle *p;
    float inverse;
    float speed;

    Sub(&line, end, start);
    inverse = 1.0f / Sqrt(Dot(&line, &line));
    Scale(&unit, &line, inverse);
    Cross(&side, up, &unit);
    while (count != 0 && (first = func_099608(&got, pool, count), got != 0)) {
        last = first + got;
        for (p = first; p != last; p++) {
            p->texture = style->look.texture;
            p->age = 0;
            p->rate = 1.0f / (Range(style->lifeMin, style->lifeMax) * 30.0f);
            p->angle = Range(0.0f, 6.2831855f);
            p->size = Range(style->sizeMin, style->sizeMax);
            p->growth = Range(style->growthMin, style->growthMax);
            p->spin = Range(0.0f, style->spinMax);
            p->gravity = style->gravity;
            p->drag = Range(config->dragMin, config->dragMax);
            p->alpha = Range(config->alphaMin, config->alphaMax);
            p->blend = style->look.bytes[3];
            p->bounce = Range(config->bounceMin, config->bounceMax);
            speed = Range(style->speedMin, style->speedMax);
            if (rand() >> 30)
                Scale(&p->vel, &side, speed);
            else
                Scale(&p->vel, &side, -speed);
            p->vel.y += Range(config->liftMin, config->liftMax);
            AddScaled(&p->pos, start, &line, Range(0.0f, 1.0f));
        }
        count -= got;
    }
}
