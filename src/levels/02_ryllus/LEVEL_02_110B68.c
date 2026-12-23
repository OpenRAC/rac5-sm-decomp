/* RAC5 role
 * Symbol: func_110B68
 * Name: EmitParticleCone
 * Kind: descriptive
 * Subsystem: Particles / Emitters
 * Confidence: high
 * Behavior: Asks the particle pool for a random number of particles between
 *   two limits and fills every one it gets. Each particle starts near the
 *   origin and flies in a random direction inside a cone around the axis,
 *   between the two given angles. Speed, start and end radius, life, spin,
 *   size and color are drawn at random from the ranges in the description, and
 *   the fade and growth steps are derived from the life.
 * Evidence: func_09DD28 is the accepted PAR_Emit, which lowers the count to
 *   what the pool can give, func_127300 mixes two colors, and the particle
 *   record is the one two accepted emitters just before it fill. D_0022CE08
 *   and D_0022CE18 are the up and forward axes used to build the cone's frame.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x110B68; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x110B68 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float life_00;
    float drag_04;
    float ring_08;
    float speed_lo_0C;
    float speed_hi_10;
    float start_lo_14;
    float start_hi_18;
    float end_lo_1C;
    float end_hi_20;
    float tilt_lo_24;
    float tilt_hi_28;
    float size_lo_2C;
    float size_hi_30;
    float time_lo_34;
    float time_hi_38;
    float fade_3C;
    unsigned int color_lo_40;
    unsigned int color_hi_44;
    unsigned int count_lo_48;
    unsigned int count_hi_4C;
} Description;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos_00;
    Vec3 velocity_0C;
    float radius_18;
    float life_1C;
    float time_20;
    float fade_24;
    float alpha_step_28;
    float yaw_cos_2C;
    float yaw_sin_30;
    float tilt_sin_34;
    float tilt_cos_38;
    float rise_3C;
    unsigned int color_40;
    float drag_44;
    float size_48;
    int state_4C;
} Particle;

extern Vec4 D_0022CE08;
extern Vec4 D_0022CE18;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern Particle *func_09DD28(unsigned int *count, int pool, int requested);
extern unsigned int func_127300(unsigned int a, unsigned int b, float t);

static __inline__ float Random(void)
{
    return (float)rand() * 4.6566129e-10f;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * Random();
}

static __inline__ float RandomUpTo(float hi)
{
    return hi * Random();
}

static __inline__ int RandomBelow(int n)
{
    return n != 0 ? rand() % n : 0;
}

static __inline__ int RandomCount(int lo, int hi)
{
    if (lo == hi) {
        return lo;
    }
    return lo + RandomBelow(hi - lo);
}

static __inline__ void AddScaled(Vec4 *o, Vec4 *a, Vec4 *d, float k)
{
    o->x = a->x + d->x * k;
    o->y = a->y + d->y * k;
    o->z = a->z + d->z * k;
}

static __inline__ void Scale(Vec4 *o, float k, Vec4 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ void Copy(Vec3 *o, Vec4 *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float c)
{
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

static __inline__ void Fill(Particle *p, Vec4 *pos, Vec4 *velocity, float radius, float life, float time,
                            float fade, float rise, float drag, float size, unsigned int color)
{
    Copy(&p->pos_00, pos);
    Copy(&p->velocity_0C, velocity);
    p->radius_18 = radius;
    p->life_1C = life;
    p->time_20 = time;
    p->fade_24 = fade;
    p->rise_3C = rise;
    p->drag_44 = drag;
    p->size_48 = size;
    p->color_40 = color;
    p->state_4C = 0;
    p->alpha_step_28 = (float)(color >> 24) / p->fade_24;
}

static __inline__ void Cross(Vec4 *o, Vec4 *a, Vec4 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec4 *v)
{
    float square;
    float length;
    float inverse;

    square = v->x * v->x + v->y * v->y + v->z * v->z;
    if (square < 2.3841858e-07f)
        return;
    length = Sqrt(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ void ScaleBy(Vec4 *o, Vec4 *v, float k)
{
    o->x = v->x * k;
    o->y = v->y * k;
    o->z = v->z * k;
}

void func_110B68(int pool, Vec4 *origin, Vec4 *axis, Description *d, float angle_lo, float angle_hi)
{
    Vec4 side;
    Vec4 up;
    unsigned int count;
    unsigned int i;
    Particle *p;

    count = RandomCount(d->count_lo_48, d->count_hi_4C);
    p = func_09DD28(&count, pool, count);
    if (count == 0)
        return;
    if (axis->y < 0.5f)
        Cross(&side, &D_0022CE08, axis);
    else
        Cross(&side, &D_0022CE18, axis);
    Normalize(&side);
    Cross(&up, axis, &side);
    for (i = 0; i < count; i++) {
        Vec4 pos;
        Vec4 velocity;
        float spread;
        float width;
        float heading;
        float angle;
        float start;
        float rise;
        float time;
        float fade;
        float tilt;
        float size;
        float sine;
        float cosine;
        unsigned int color;

        pos.w = 1.0f;
        velocity.w = 1.0f;
        spread = RandomRange(angle_lo, angle_hi);
        Scale(&velocity, cosf(spread), axis);
        width = sinf(spread);
        heading = Random() * 6.2831855f;
        AddScaled(&velocity, &velocity, &side, width * cosf(heading));
        AddScaled(&velocity, &velocity, &up, width * sinf(heading));
        AddScaled(&pos, origin, &velocity, RandomUpTo(d->ring_08));
        ScaleBy(&velocity, &velocity, RandomRange(d->speed_lo_0C, d->speed_hi_10));
        start = RandomRange(d->start_lo_14, d->start_hi_18);
        rise = RandomRange(d->end_lo_1C, d->end_hi_20);
        time = RandomRange(d->time_lo_34, d->time_hi_38);
        rise = (rise - start) / time;
        fade = d->fade_3C * time;
        tilt = RandomRange(d->tilt_lo_24, d->tilt_hi_28);
        color = func_127300(d->color_lo_40, d->color_hi_44, Random());
        size = RandomRange(d->size_lo_2C, d->size_hi_30);
        Fill(p, &pos, &velocity, start, d->life_00, time, fade, rise, d->drag_04, size, color);
        angle = RandomRange(-3.1415927f, 3.1415927f);
        cosine = cosf(angle);
        sine = SineFromCosine(angle, cosine);
        p->yaw_cos_2C = cosine;
        p->yaw_sin_30 = sine;
        cosine = cosf(tilt);
        sine = SineFromCosine(tilt, cosine);
        p->tilt_sin_34 = sine;
        p->tilt_cos_38 = cosine;
        p++;
    }
}
