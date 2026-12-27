/* RAC5 role
 * Symbol: func_072520
 * Name: UpdateOrbitingSpark
 * Kind: descriptive
 * Subsystem: Particles / Object effects
 * Confidence: medium
 * Behavior: Update of a particle that floats around an object. It releases
 *   the particle when the object is being removed. After a start delay it
 *   counts the age, starts again at a new random place when the life time is
 *   over, fades the opacity during the last ten frames, turns the sprite by a
 *   fixed angle and lifts it with a speed that grows with the age.
 * Evidence: func_072898 places the particle again around its center and
 *   resets its age, func_1BBF50 converts the opacity to an integer and
 *   func_090798 releases a particle unless it is the tracked one of
 *   D_001C7018. LEVEL_04:0x07A8C8 creates the particle and installs this
 *   update.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x072678
 */

/* LEVEL_24.REL:0x072678 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Particle Particle;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Object;

typedef struct {
    unsigned int color;
    float radius;
    char pad08[8];
    float rise;
    char pad14[8];
    float lifeTime;
} Settings;

typedef struct {
    Object *owner;
    Vec3 center;
    unsigned int delay;
    unsigned int age;
    const Settings *settings;
} Orbit;

struct Particle {
    void (*update)(Particle *particle);
    unsigned char hidden;
    char pad05[3];
    unsigned int color;
    Vec3 position;
    float size;
    float sine;
    float cosine;
    Orbit orbit;
};

struct ActiveParticle {
    Particle *record;
};

extern struct ActiveParticle D_001C7018;

extern void func_072898(Particle *particle);
extern void func_090798(Particle *particle);
extern unsigned int func_1BBF50(float value);

static inline void Release(Particle *particle)
{
    if (particle != 0) {
        if (particle == D_001C7018.record)
            D_001C7018.record = 0;
        else
            func_090798(particle);
    }
}

static inline float GetAlpha(unsigned int color)
{
    return color >> 24;
}

static inline unsigned int SetAlpha(unsigned int color, float alpha)
{
    return (func_1BBF50(alpha) << 24) | (color & 0xFFFFFF);
}

static inline void Rotate(Particle *particle, float sine, float cosine)
{
    float y = particle->cosine * cosine - particle->sine * sine;
    float x = particle->sine * cosine + particle->cosine * sine;

    particle->sine = x;
    particle->cosine = y;
}

void func_072520(Particle *particle)
{
    Orbit *orbit = &particle->orbit;

    if (orbit->owner->flags & 0x16) {
        Release(particle);
        return;
    }
    if (orbit->delay != 0)
        orbit->delay--;
    if (particle->hidden || orbit->delay != 0)
        return;
    particle->hidden = 0;
    orbit->age++;
    if (orbit->age > orbit->settings->lifeTime)
        func_072898(particle);
    if (orbit->settings->lifeTime - orbit->age < 8.0f) {
        float alpha = GetAlpha(particle->color) - 12.0f;

        if (alpha < 0.0f)
            alpha = 0.0f;
        particle->color = SetAlpha(particle->color, alpha);
    }
    Rotate(particle, 0.19867f, 0.98007f);
    particle->position.y += orbit->settings->rise + orbit->age * (0.001f * STEP * STEP);
}
