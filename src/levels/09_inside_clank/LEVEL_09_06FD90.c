/* RAC5 role
 * Symbol: func_06FD90
 * Name: EmitBoneTrailParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits particles along every bone of an animated object. For each
 *   bone after the first it takes the line from the parent joint to the joint
 *   in world space, skips a bone that is too short or has no size, and
 *   requests a number of particles that grows with the length and the density
 *   of the trail record. At each point it starts a particle in one group, a
 *   smaller one that turns the other way in a second group, and, when a spark
 *   record is given and a random draw falls under its chance, two sparks that
 *   move along a fixed direction. Sizes, life times, angles and spins are
 *   drawn at random between the limits of the records. Returns nothing.
 * Evidence: func_088638 gives the bone count, func_088680 and func_088648
 *   the matrices of the parent and of the bone, and func_093ED8 returns the
 *   particle records of the groups D_001DFE9C, D_001DFEA0 and D_001DFEA8.
 *   LEVEL_01:0x073ED8 calls it with two constant records. The exact meaning of
 *   some particle fields is inferred from their use as cosine, sine, life and
 *   colour.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x06FD90; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x06FD90 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    char pad00[0x10];
    float scale;
} Model;

typedef struct {
    char pad00[0x1C];
    Model *model;
} Skin;

typedef struct {
    int unk00;
    Skin *skin;
    char pad08[0x34 - 0x08];
} Part;

typedef struct {
    int unk00;
    Part *parts;
} Class;

typedef struct {
    Matrix matrix;
    Class *cls;
    unsigned char part;
} Object;

typedef struct {
    float size_min;
    float size_max;
    float angle;
    int spin_min;
    int spin_max;
    int life_min;
    int life_max;
    float fade;
    unsigned int color_a;
    unsigned int color_b;
    float density;
    float drag;
} Trail;

typedef struct {
    unsigned int color_a;
    unsigned int color_b;
    float chance;
    float speed;
    int life_min;
    int life_max;
    int spin_min;
    int spin_max;
    float size_min;
    float size_max;
    float end_min;
    float end_max;
    float angle;
} Spark;

typedef struct {
    Vec3 pos;
    Vec3 velocity;
    float size;
    float drag;
    float life;
    float fade;
    float rate;
    float turn_cos;
    float turn_sin;
    float spin_sin;
    float spin_cos;
    float grow;
    unsigned int color;
    float weight;
    float spin;
    int alpha;
} Particle;

extern const Vec3 D_00201A78;
extern const Vec3 D_00201A88;
extern int D_001DFE9C;
extern int D_001DFEA0;
extern int D_001DFEA8;

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern unsigned int func_088638(void);
extern Matrix *func_088648(unsigned int bone, int enabled);
extern Matrix *func_088680(unsigned int bone, int adjust);
extern void func_11EF40(Vec3 *out, const Matrix *matrix, const Vec3 *in);
extern unsigned int func_1D50E0(float x);
extern Particle *func_093ED8(int *count, int group, int request);

static inline Matrix *GetBone(unsigned int bone)
{
    return func_088648(bone, 0);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomFloat(void)
{
    return rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomFloat();
}

static inline int RandomBelow(int range)
{
    if (range)
        return rand() % range;
    return 0;
}

static inline int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static inline const int *MinRef(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Square(float x)
{
    return x * x;
}

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return x * x + y * y + z * z;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Scale(Vec3 *d, const Vec3 *v, float k)
{
    d->x = k * v->x;
    d->y = k * v->y;
    d->z = k * v->z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void SetScaled(Vec3 *d, const Vec3 *v, float k)
{
    Scale(d, v, k);
}

static inline void SinCos(float angle, float *s, float *c)
{
    float cosine = cosf(angle);
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    *s = sine;
    *c = cosine;
}

static inline void Start(Particle *p, const Vec3 *pos, const Vec3 *velocity, float size, float drag, float life,
                         float fade, float angle, float grow, unsigned int color, float weight, float spin)
{
    Copy(&p->pos, pos);
    Copy(&p->velocity, velocity);
    p->size = size;
    p->drag = drag;
    p->life = life;
    p->fade = fade;
    p->grow = grow;
    p->color = color;
    p->weight = weight;
    p->spin = spin;
    p->alpha = 1000;
    p->rate = (float)(p->color >> 24) / p->fade;
    SinCos(RandomRange(-3.1415927410125732f, 3.1415927410125732f), &p->turn_sin, &p->turn_cos);
    SinCos(angle, &p->spin_sin, &p->spin_cos);
}

void func_06FD90(Object *obj, Trail *trail, Spark *spark)
{
    Vec3 from;
    Vec3 to;
    Vec3 delta;
    Vec4 push;
    Vec4 pos;
    int got;
    int count;
    int extra;
    int one;
    float model_scale = obj->cls->parts[obj->part].skin->model->scale;
    float density = trail->density * model_scale * Sqrt(Dot((Vec3 *)&obj->matrix.row[2], (Vec3 *)&obj->matrix.row[2]));
    float shortest = Square(1.0f / density);
    unsigned int bones;
    unsigned int i;

    bones = func_088638();
    for (i = 1; i < bones; i++) {
        Matrix *parent = func_088680(i, 0);
        Matrix *bone = GetBone(i);
        float distance;
        unsigned int threshold;
        Particle *first;
        Particle *second;
        Particle *end;
        unsigned int k;

        distance = DistanceSquared((Vec3 *)&parent->row[3], (Vec3 *)&bone->row[3]);
        if (distance < shortest)
            continue;
        if (Dot((Vec3 *)&bone->row[2], (Vec3 *)&bone->row[2]) < 1e-05f)
            continue;
        Scale(&from, (Vec3 *)&parent->row[3], model_scale);
        Scale(&to, (Vec3 *)&bone->row[3], model_scale);
        func_11EF40(&from, &obj->matrix, &from);
        func_11EF40(&to, &obj->matrix, &to);
        Sub(&delta, &to, &from);
        threshold = 0;
        if (spark) {
            threshold = func_1D50E0(spark->chance * 2147483648.0f);
            SetScaled((Vec3 *)&push, &D_00201A88, spark->speed);
            push.w = 1.0f;
        }
        count = density * Sqrt(distance);
        if (count <= 0)
            continue;
        first = func_093ED8(&got, D_001DFE9C, count);
        count = *MinRef(&count, &got);
        second = func_093ED8(&extra, D_001DFEA0, count);
        end = second + extra;
        for (k = 0; k < count; k++) {
            float t = (float)k / (float)count;
            float life;
            float size;
            float fade;
            float angle;
            float spin;

            AddScaled((Vec3 *)&pos, &from, &delta, t);
            pos.w = 1.0f;
            life = RandomInt(trail->life_min, trail->life_max);
            size = RandomRange(trail->size_min, trail->size_max);
            fade = life * trail->fade;
            angle = RandomRange(-trail->angle, trail->angle);
            spin = RandomInt(trail->spin_min, trail->spin_max);
            if (second != end) {
                Start(second, (Vec3 *)&pos, &D_00201A78, size, trail->drag, life, fade, angle, 0.0f, trail->color_a, 0.0f, spin);
                second++;
            }
            Start(first, (Vec3 *)&pos, &D_00201A78, size * 0.6f, trail->drag, life, fade, -angle, 0.0f, trail->color_b, 0.0f, spin);
            first++;
            if (spark && rand() <= threshold) {
                Particle *p;
                float grow;

                life = RandomInt(spark->life_min, spark->life_max);
                size = RandomRange(spark->size_min, spark->size_max);
                grow = (RandomRange(spark->end_min, spark->end_max) - size) / life;
                spin = RandomInt(spark->spin_min, spark->spin_max);
                angle = RandomRange(-spark->angle, spark->angle);
                p = func_093ED8(&one, D_001DFEA8, 1);
                if (p) {
                    Start(p, (Vec3 *)&pos, (Vec3 *)&push, size, 0.0f, life, life, angle, grow, spark->color_a, 1.0f, spin);
                    p = func_093ED8(&one, D_001DFEA8, 1);
                    if (p)
                        Start(p, (Vec3 *)&pos, (Vec3 *)&push, size * 0.6f, 0.0f, life, life, -angle, grow * 0.6f, spark->color_b, 1.0f, spin);
                }
            }
        }
    }
}
