/* RAC5 role
 * Symbol: func_0ED3E0
 * Name: EmitRingParticles
 * Kind: descriptive
 * Subsystem: Engine / Particle emitters
 * Confidence: high
 * Behavior: Emits a random number of particles from a transform. Each one
 *   starts on a ring segment around the transform axis and gets a velocity
 *   along the axis or in a random direction between two angles, a lifetime, a
 *   fade rate, a color between two limits, a size, a random yaw and a tilt.
 *   All ranges come from the description record.
 * Evidence: func_088C08 is the PAR_Emit wrapper that returns the new
 *   records, and func_100988 blends the two colors of the description. Every
 *   value is the low limit plus the range times rand scaled to one. The sine
 *   and cosine pairs of the two angles are stored in the record; which axes
 *   they turn is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0ED3E0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0ED3E0 */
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
    Vec4 pos;
} Mat4;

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

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern Particle *func_088C08(unsigned int *count, int pool, int requested);
extern unsigned int func_100988(unsigned int a, unsigned int b, float t);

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

void func_0ED3E0(int pool, Mat4 *m, Description *d, int along, float half, float angle_lo, float angle_hi)
{
    unsigned int count;
    unsigned int i;
    Particle *p;

    count = RandomCount(d->count_lo_48, d->count_hi_4C);
    p = func_088C08(&count, pool, count);
    for (i = 0; i < count; i++) {
        Vec4 pos;
        Vec4 velocity;
        float ring[2];
        float angle;
        float radius;
        float width;
        float rise;
        float time;
        float fade;
        float tilt;
        float size;
        float yaw;
        float sine;
        float cosine;
        unsigned int color;

        pos.w = 1.0f;
        velocity.w = 1.0f;
        AddScaled(&pos, &m->pos, &m->right, RandomRange(-half, half));
        radius = RandomRange(d->start_lo_14, d->start_hi_18);
        angle = Random() * 2.0f * 3.1415927f;
        ring[0] = cosf(angle);
        ring[1] = sinf(angle);
        width = RandomUpTo(d->ring_08);
        AddScaled(&pos, &pos, &m->up, radius + ring[0] * width);
        AddScaled(&pos, &pos, &m->forward, ring[1] * width);
        rise = RandomRange(d->end_lo_1C, d->end_hi_20);
        time = RandomRange(d->time_lo_34, d->time_hi_38);
        rise = rise - radius;
        rise = rise / time;
        if (along) {
            float speed = RandomRange(d->speed_lo_0C, d->speed_hi_10);

            Scale(&velocity, speed, &m->forward);
            Scale(&velocity, rise, &m->up);
        } else {
            float range = angle_hi - angle_lo;
            float speed = RandomRange(d->speed_lo_0C, d->speed_hi_10);
            float direction = angle_lo + range * Random();

            Scale(&velocity, cosf(direction) * speed, &m->forward);
            AddScaled(&velocity, &velocity, &m->up, sinf(direction) * speed);
        }
        fade = d->fade_3C * time;
        tilt = RandomRange(d->tilt_lo_24, d->tilt_hi_28);
        color = func_100988(d->color_lo_40, d->color_hi_44, Random());
        size = RandomRange(d->size_lo_2C, d->size_hi_30);
        Fill(p, &pos, &velocity, radius, d->life_00, time, fade, rise, d->drag_04, size, color);
        yaw = RandomRange(-3.1415927f, 3.1415927f);
        cosine = cosf(yaw);
        sine = SineFromCosine(yaw, cosine);
        p->yaw_cos_2C = cosine;
        p->yaw_sin_30 = sine;
        cosine = cosf(tilt);
        sine = SineFromCosine(tilt, cosine);
        p->tilt_sin_34 = sine;
        p->tilt_cos_38 = cosine;
        p++;
    }
}
