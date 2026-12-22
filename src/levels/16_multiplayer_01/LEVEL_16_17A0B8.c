/* RAC5 role
 * Symbol: func_17A0B8
 * Name: EmitParticleFan
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits a fan of particles in one group. The number is a random
 *   arc divided by the angle step, at least one, and is requested in portions.
 *   Each record gets two blended colours, a random life, turn, size and spin,
 *   a velocity along the current direction and a start position along that
 *   direction that depends on its place in the fan; the direction is then
 *   turned by the angle step around the axis, and is left changed for the
 *   caller. Returns nothing.
 * Evidence: func_0881C8 returns the records and the number granted; the
 *   record size is 60 bytes; func_1062D8 receives the direction, the axis and
 *   the sine and cosine of the step at 0x0C of the settings. The last
 *   parameter only adds 0.18 times its distance from 30 divided by 60 to size
 *   and position, and its meaning is unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x17A0B8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x17A0B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float speed;
    float arc_min;
    float arc_max;
    float step;
    float size_min;
    float size_max;
    float size_ratio;
    float life_min;
    float life_max;
    float spin_max;
    unsigned int color_from;
    unsigned int color_to;
    unsigned int glow_from;
    unsigned int glow_to;
} Settings;

typedef struct {
    Vec3 pos;
    Vec3 velocity;
    unsigned int color;
    unsigned int glow;
    int age;
    float rate;
    float turn;
    float spin;
    float size;
    float width;
    int alpha;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int func_196D18(float x);
extern Particle *func_0881C8(int *count, int group, int request);
extern void func_1062D8(Vec3 *out, Vec3 *in, Vec3 *axis, float s, float c);

static inline float RandomFloat(void)
{
    return rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomFloat();
}

static inline unsigned int BlendColor(unsigned int from, unsigned int to, float t)
{
    float s = 1.0f - t;
    int r = (from & 0xFF) * s + (to & 0xFF) * t;
    int g = ((from >> 8) & 0xFF) * s + ((to >> 8) & 0xFF) * t;
    int b = ((from >> 16) & 0xFF) * s + ((to >> 16) & 0xFF) * t;
    int a = ((from >> 24) & 0xFF) * s + ((to >> 24) & 0xFF) * t;

    return (a << 24) | (b << 16) | (g << 8) | r;
}

static inline const unsigned int *MaxRef(const unsigned int *a, const unsigned int *b)
{
    return *b < *a ? a : b;
}

static inline void Scale(Vec3 *d, const Vec3 *v, float k)
{
    d->x = k * v->x;
    d->y = k * v->y;
    d->z = k * v->z;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Rotate(Vec3 *v, Vec3 *axis, float angle)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    func_1062D8(v, v, axis, s, c);
}

void func_17A0B8(int group, Settings *settings, Vec3 *position, Vec3 *axis, Vec3 *direction, float scale)
{
    float steps = RandomRange(settings->arc_min, settings->arc_max) / settings->step;
    unsigned int least = 1;
    unsigned int wanted = func_196D18(steps);
    unsigned int count = *MaxRef(&least, &wanted);
    float part = 1.0f / (float)count;
    float extra = (scale - 30.0f) / 60.0f * 0.18f;
    int emitted;

    while (count != 0) {
        Particle *particles = func_0881C8(&emitted, group, count);
        Particle *end;
        Particle *p;
        unsigned int i;

        if (emitted == 0)
            break;
        end = particles + emitted;
        for (p = particles, i = 0; p != end; p++, i++) {
            p->glow = BlendColor(settings->glow_from, settings->glow_to, count);
            p->color = BlendColor(settings->color_from, settings->color_to, rand() * 4.6566123179658803e-10f);
            p->age = 0;
            p->rate = 1.0f / (RandomRange(settings->life_min, settings->life_max) * 60.0f);
            p->turn = RandomRange(-3.1415927410125732f, 3.1415927410125732f);
            p->size = RandomRange(settings->size_min, settings->size_max) + extra;
            p->width = p->size * settings->size_ratio;
            p->spin = RandomRange(0.0f, settings->spin_max);
            p->alpha = p->glow >> 24;
            Scale(&p->velocity, direction, settings->speed);
            AddScaled(&p->pos, position, direction, settings->speed * ((count - i) * part) + extra);
            Rotate(direction, axis, settings->step);
        }
        count -= emitted;
    }
}
