/* USA LEVEL_01.REL, 0x0E91B0. Initialize the particle's next direction,
 * the transition to its next color, and the value change per update. */
typedef struct {
    float value_min, value_max;
    float angle_min, angle_max;
    int lifetime_min, lifetime_max;
    int transition_min, transition_max;
    unsigned int count;
    int color_min, color_max;
} ParticleEmitter;

typedef struct {
    ParticleEmitter *emitter;
    int lifetime;
    float sine, cosine;
    unsigned int transition_start;
    signed char channel_delta[4];
    float target_value, value_delta;
} ParticleTransition;

typedef struct {
    unsigned char reserved_00[8];
    unsigned int color;
    float position[3];
    float value;
    float sine, cosine;
    ParticleTransition transition;
} Particle;

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern int func_120FB8(int, int, float);

static __inline__ float random_fraction(void)
{
    return (float)rand() * 4.6566128730773926e-10f;
}

static __inline__ int random_time(int first, int last)
{
    int span = last - first;

    return first + (span ? rand() % span : 0);
}

void func_0E91B0(Particle *particle)
{
    ParticleTransition *transition = &particle->transition;
    ParticleEmitter *emitter = transition->emitter;
    float low = emitter->angle_min;
    float angle = low + (emitter->angle_max - low) * random_fraction();
    float cosine, sine;
    int color;
    unsigned int next_color;
    unsigned int duration;
    const unsigned char *current;
    const unsigned char *target;

    if (rand() & 1)
        angle = -angle;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    particle->sine = angle < 0.0f ? -sine : sine;
    particle->cosine = cosine;

    transition->lifetime = random_time(emitter->lifetime_min, emitter->lifetime_max);
    duration = random_time(emitter->transition_min, emitter->transition_max);
    color = func_120FB8(emitter->color_min, emitter->color_max, random_fraction());
    next_color = (unsigned int)color | ((unsigned int)(rand() % 47 + 80) << 24);
    current = (const unsigned char *)&particle->color;
    target = (const unsigned char *)&next_color;
    transition->channel_delta[0] = (int)((target[3] - current[3]) / (float)duration);
    transition->channel_delta[1] = (int)((target[2] - current[2]) / (float)duration);
    transition->channel_delta[2] = (int)((target[1] - current[1]) / (float)duration);
    transition->transition_start = (unsigned int)transition->lifetime - duration;
    transition->channel_delta[3] = (int)((target[0] - current[0]) / (float)duration);

    low = emitter->value_min;
    transition->target_value = low + (emitter->value_max - low) * random_fraction();
    transition->value_delta = (transition->target_value - particle->value)
                            / (float)random_time(emitter->transition_min, emitter->transition_max);
}

/* Local linked comparison at LEVEL_01: 972 of 1040 bytes, 248 differing words, first at +0x4.
 * Check the channel conversion mode and recover when the compiler keeps the unsigned duration live.
 */
