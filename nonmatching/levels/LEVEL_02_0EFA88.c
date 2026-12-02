/* USA LEVEL_02.REL:0x0EFA88. 784 of 816 bytes, 200 differing words starting at +0x04 with pinned.
 * Recover emitter parameter lifetimes and realign the named math calls.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { float m[16]; } Mat4;
typedef struct {
    float speed_min, speed_max;
    float scale_min, scale_max;
    float spin_min, spin_max;
    int hold_min, hold_max;
    int ramp_min, ramp_max;
    float cone;
    unsigned int count;
    unsigned int color_min, color_max;
} Emitter;

typedef struct {
    Vec3 local;
    Emitter *emitter;
    Mat4 *transform;
    int frame, hold;
    float rise, fall, alpha, alpha_limit;
    unsigned char spin, tracks_source;
} ParticleState;

typedef struct {
    char reserved[6];
    unsigned char angle;
    char reserved_07;
    unsigned int color;
    Vec3 source_position;
    float scale;
    unsigned int base_color;
    Vec3 transformed;
    float base_scale;
    ParticleState fade;
} Particle;

extern int rand(void);
extern float cosf(float);
extern float sinf(float);
extern unsigned int func_127300(unsigned int, unsigned int, float);
extern void func_12C1D8(Vec3 *, Mat4 *, Vec3 *);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.6566128730773926e-10f;
}

static __inline__ int RandomRange(int low, int high)
{
    int width = (int)((unsigned int)high - (unsigned int)low);

    return (int)((unsigned int)low + (width ? (unsigned int)(rand() % width) : 0U));
}

void func_0EFA88(Particle *particle)
{
    ParticleState *state = &particle->fade;
    Emitter *emitter = state->emitter;
    float unit = RandomUnit();
    unsigned int color = func_127300(emitter->color_min, emitter->color_max, unit);
    float speed, cone, scale, spin;

    particle->base_color = color;
    particle->color = color;
    speed = emitter->speed_min;
    speed += (emitter->speed_max - speed) * RandomUnit();
    cone = emitter->cone;
    if (__builtin_fabsf(cone) <= 0.00001f) {
        state->local.x = 0.0f;
        state->local.y = speed;
        state->local.z = 0.0f;
    } else {
        float inclination = cone * RandomUnit();
        float azimuth = RandomUnit();
        float x, z, radius;

        azimuth = (azimuth + azimuth) * 3.1415927410125732f;
        x = cosf(azimuth);
        z = sinf(azimuth);
        state->local.y = cosf(inclination) * speed;
        radius = sinf(inclination) * speed;
        state->local.x = radius * x;
        state->local.z = radius * z;
    }
    func_12C1D8(&particle->transformed,
                                             state->transform, &state->local);
    scale = emitter->scale_min;
    scale += (emitter->scale_max - scale) * RandomUnit();
    particle->base_scale = scale;
    particle->scale = scale;
    particle->angle = (unsigned char)(rand() % 256);
    spin = emitter->spin_min;
    spin += (emitter->spin_max - spin) * RandomUnit();
    state->spin = (unsigned char)(int)(spin * 256.0f);
    if (state->spin == 0)
        state->spin = 1;

    {
        int hold = RandomRange(emitter->hold_min, emitter->hold_max);

        state->frame = 0;
        state->hold = hold;
    }
    state->alpha = 0.0f;
    state->alpha_limit = (float)(80 + rand() % 47);
    state->rise = state->alpha_limit / (float)RandomRange(emitter->ramp_min, emitter->ramp_max);
    state->fall = -state->alpha_limit / (float)RandomRange(emitter->ramp_min, emitter->ramp_max);
}
