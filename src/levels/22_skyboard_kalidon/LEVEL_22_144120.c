/* RAC5 role
 * Symbol: func_144120
 * Name: SpawnParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Fills one particle with random values between the bounds of its
 *   settings record. The life is at least 1. Velocity is a fixed direction
 *   times a start speed, and the acceleration follows from the start speed,
 *   end speed and life. The size is either random and constant or grows to a
 *   random size over the life. Two angles are random, and the start and end
 *   colours are blends between two packed colours each, with one shared or two
 *   separate random weights.
 * Evidence: rand is called once per value and scaled to 0 to 1. The
 *   direction comes from D_00175308. Two byte switches in the settings choose
 *   the constant size and the shared colour weight; the names of the fields
 *   are inferred from how each value is computed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x144120; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x144120 */
extern int rand(void);

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Range {
    float low;
    float high;
} Range;

typedef struct ParticleSettings {
    Range size;
    Range life;
    float delay;
    Range start_speed;
    Range end_speed;
    Range angle;
    Range spin;
    unsigned int start_color[2];
    unsigned int end_color[2];
    unsigned char size_linked;
    unsigned char color_linked;
} ParticleSettings;

typedef struct Particle {
    char pad00[0xC];
    Vec3 velocity;
    float end_time;
    float life;
    unsigned int start_color;
    unsigned int end_color;
    float size;
    float growth;
    float angle;
    float spin;
    float age;
    float acceleration;
} Particle;

extern Vec3 D_00175308;

static __inline__ float Rand01(void)
{
    return (float)rand() * 4.6566123e-10f;
}

static __inline__ float RandRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void Scale(Vec3 *out, Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ unsigned int Pack(int r, int g, int b, int a)
{
    return a << 24 | b << 16 | g << 8 | r;
}

static __inline__ unsigned int BlendColor(unsigned int from, unsigned int to, float t)
{
    float s = 1.0f - t;
    int r = (int)((float)(from & 0xFF) * s + (float)(to & 0xFF) * t);
    int g = (int)((float)(from >> 8 & 0xFF) * s + (float)(to >> 8 & 0xFF) * t);
    int b = (int)((float)(from >> 16 & 0xFF) * s + (float)(to >> 16 & 0xFF) * t);
    int a = (int)((float)(from >> 24 & 0xFF) * s + (float)(to >> 24 & 0xFF) * t);

    return Pack(r, g, b, a);
}

void func_144120(Particle *p, ParticleSettings *s)
{
    float t;
    float start;
    float end;
    float mix;

    p->life = RandRange(s->life.low, s->life.high);
    if (p->life < 1.0f)
        p->life = 1.0f;
    p->end_time = p->life + RandRange(0.0f, s->delay);
    t = Rand01();
    end = Lerp(s->start_speed.low, s->start_speed.high, t);
    start = Lerp(s->end_speed.low, s->end_speed.high, t);
    p->age = 0.0f;
    p->acceleration = (end - start) / p->life;
    Scale(&p->velocity, &D_00175308, start / p->life);
    if (!s->size_linked) {
        t = Rand01();
        p->size = Lerp(s->size.low, s->size.high, t);
        p->growth = 0.0f;
    } else {
        p->size = 0.0f;
        p->growth = Lerp(s->size.low, s->size.high, t) / p->life;
    }
    p->angle = RandRange(s->angle.low, s->angle.high);
    p->spin = RandRange(s->spin.low, s->spin.high);
    mix = Rand01();
    p->start_color = BlendColor(s->start_color[0], s->start_color[1], mix);
    if (!s->color_linked)
        mix = Rand01();
    p->end_color = BlendColor(s->end_color[0], s->end_color[1], mix);
}
