/* RAC5 role
 * Symbol: func_10C9D0
 * Name: EmitConeParticlesWithSpin
 * Kind: descriptive
 * Subsystem: Particles / Emitter
 * Confidence: high
 * Behavior: Requests particles from a group in runs until the wanted number
 *   is reached or no slot is free. For every particle it draws a start
 *   distance, two sizes, a lifetime, a speed, a cone angle around the vertical
 *   axis, a turn, a spin and a fade value from one random seed. It stores the
 *   position and velocity along that direction, the sine and cosine of the
 *   turn and of the spin, the colour and the size change. The remaining life
 *   is reduced by the age, which grows by the given step for each particle.
 * Evidence: The factors 16807, 127773 and 2836 form a minimal standard
 *   random generator, and func_09A760 returns the first free particle and the
 *   size of the run. The names of the two sizes and of the fade value are
 *   inferred from the stored difference and the flag at 0x34 of the settings;
 *   the effect is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x10C9D0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x10C9D0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float sizeLow;
    float sizeHigh;
    float endLow;
    float endHigh;
    float lifeLow;
    float lifeHigh;
    float speedLow;
    float speedHigh;
    float gravity;
    float spin;
    unsigned int colour;
    float fadeLow;
    float fadeHigh;
    unsigned char fades;
} Style;

typedef struct {
    Vec3 position;
    float startLow;
    float startHigh;
    float cosineLow;
    float cosineHigh;
    Style *style;
} Burst;

typedef struct {
    float life;
    float decay;
    Vec3 position;
    Vec3 velocity;
    unsigned int colour;
    float gravity;
    float endSize;
    float sizeChange;
    float cosine;
    float sine;
    float spinCosine;
    float spinSine;
    float alpha;
    float fade;
    float fadeStart;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float fabsf(float x);
extern float sqrtf(float x);
extern Particle *func_09A760(int *count, int group, int requested);

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline float NextSeed(float seed)
{
    float q = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float SineOf(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

void func_10C9D0(int group, Burst *burst, int requested, float age, float step)
{
    int count;
    float startLow = burst->startLow;
    float startStep = (burst->startHigh - startLow) * 4.656612873077393e-10f;
    float sizeLow = burst->style->sizeLow;
    float sizeStep = (burst->style->sizeHigh - sizeLow) * 4.656612873077393e-10f;
    float endLow = burst->style->endLow;
    float endStep = (burst->style->endHigh - endLow) * 4.656612873077393e-10f;
    float lifeLow = burst->style->lifeLow;
    float lifeStep = (burst->style->lifeHigh - lifeLow) * 4.656612873077393e-10f;
    float speedLow = burst->style->speedLow;
    float speedStep = (burst->style->speedHigh - speedLow) * 4.656612873077393e-10f;
    float cosineLow = burst->cosineLow;
    float cosineStep = (burst->cosineHigh - cosineLow) * 4.656612873077393e-10f;
    float spinLow = -burst->style->spin;
    float spinStep = (2.0f * burst->style->spin) * 4.656612873077393e-10f;
    float fadeLow = burst->style->fadeLow;
    float fadeStep = (burst->style->fadeHigh - fadeLow) * 4.656612873077393e-10f;
    unsigned int colour;
    float alpha;
    float gravity;
    int fades;
    float originX;
    float originY;
    float originZ;
    float time;
    float seed;

    colour = burst->style->colour & 0xFFFFFF;
    alpha = (float)((burst->style->colour >> 24) & 0xFF) + 0.9f;
    fades = burst->style->fades;
    gravity = burst->style->gravity;
    originX = burst->position.x;
    originY = burst->position.y;
    originZ = burst->position.z;
    time = age;
    seed = (float)rand();

    while (requested > 0) {
        Particle *first = func_09A760(&count, group, requested);
        Particle *particle;
        Particle *end;

        if (count == 0)
            break;
        end = first + count;
        for (particle = first; particle != end; particle++) {
            float start;
            float size;
            float endSize;
            float life;
            float speed;
            float cosine;
            float angle;
            float spin;
            float turn;
            float fade;
            float random = seed;
            float decay;
            float c;
            float s;
            float r;
            float x;
            float z;
            float turnCosine;
            float turnSine;
            float spinCosine;
            float spinSine;

            random = NextSeed(random);
            start = startLow + startStep * random;
            random = NextSeed(random);
            size = sizeLow + sizeStep * random;
            random = NextSeed(random);
            endSize = endLow + endStep * random;
            random = NextSeed(random);
            life = lifeLow + lifeStep * random;
            random = NextSeed(random);
            speed = speedLow + speedStep * random;
            random = NextSeed(random);
            cosine = cosineLow + cosineStep * random;
            random = NextSeed(random);
            angle = random * 2.925836239953128e-09f + -3.1415927410125732f;
            random = NextSeed(random);
            spin = spinLow + spinStep * random;
            random = NextSeed(random);
            turn = random * 2.925836239953128e-09f + -3.1415927410125732f;
            random = NextSeed(random);
            fade = fadeLow + fadeStep * random;
            seed = random;
            c = cosf(angle);
            s = SineOf(angle, c);
            r = Sqrt(1.0f - cosine * cosine);
            x = c * r;
            z = s * r;
            decay = 1.0f / life;
            turnCosine = cosf(turn);
            turnSine = SineOf(turn, turnCosine);
            particle->cosine = turnCosine;
            particle->sine = turnSine;
            spinCosine = cosf(spin);
            spinSine = SineOf(spin, spinCosine);
            particle->spinSine = spinSine;
            particle->spinCosine = spinCosine;
            particle->gravity = gravity;
            Set(&particle->position, originX + x * start, originY + cosine * start, originZ + z * start);
            Set(&particle->velocity, x * speed, cosine * speed, z * speed);
            particle->colour = colour;
            particle->endSize = endSize;
            particle->alpha = alpha;
            particle->life = 1.0f - time * decay;
            particle->decay = decay;
            particle->sizeChange = size - endSize;
            particle->fade = fade;
            if (fades)
                particle->fadeStart = fade;
            else
                particle->fadeStart = 1.0f;
            time += step;
        }
        requested -= count;
    }
}
