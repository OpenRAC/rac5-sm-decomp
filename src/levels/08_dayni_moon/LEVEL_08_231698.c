/* RAC5 role
 * Symbol: func_231698
 * Name: EmitSpinningParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits the wanted number of particles from one point, in as many
 *   record blocks as the particle pool grants, and stops when it grants none.
 *   Each particle draws nine values from one random chain: start size, end
 *   size, life, speed, height and angle of the direction, tilt, turn and spin.
 *   It stores the position reached after its starting age, the velocity, the
 *   fade and hold values derived from the life, the sine and cosine of the
 *   turn, and the settings that every particle shares. Each next particle is
 *   one step older.
 * Evidence: The random chain uses the constants 127773, 16807 and 2836 like
 *   the other emitters of this module, func_09F6B0 is PAR_Emit, and
 *   UpdateLunaBossBomb (LEVEL_08:0x1B44E0) calls this function with a count,
 *   the age of the first particle and the step between two particles. The
 *   update function of these records was not identified, so the meaning of
 *   some shared settings is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x231698; one complete USA placement
 */

/* LEVEL_08.REL:0x231698 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float startMin, startMax;
    float endMin, endMax;
    float hold;
    float fadeTime;
    float fade_18;
    float lifeMin, lifeMax;
    float speedMin, speedMax;
    float value_2C;
    float tilt;
    unsigned int color;
    float spinMin, spinMax;
    float value_40;
} Settings;

typedef struct {
    Vec3 center;
    float heightMin;
    float value_10;
    Settings *settings;
} Emitter;

typedef struct {
    float age;
    float rate;
    float hold;
    float fade;
    float fadeRate;
    float fade_14;
    Vec3 pos;
    Vec3 velocity;
    unsigned int color;
    float size;
    float shrink;
    float value_3C;
    float tilt;
    float turnCosine;
    float turnSine;
    float spin;
    float value_50;
    float value_54;
    char pad_58[4];
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_09F6B0(int *count, int handle, int wanted);

static __inline__ float NextRandom(float seed)
{
    float high = (float)(int)(seed * 7.826379e-06f);

    return __builtin_fabsf((seed - high * 127773.0f) * 16807.0f - high * 2836.0f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void Set3(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_231698(int handle, Emitter *emitter, int wanted, float age, float step)
{
    Settings *settings = emitter->settings;
    float startMin = settings->startMin;
    float startRange = (settings->startMax - startMin) * 4.6566129e-10f;
    float endMin = settings->endMin;
    float endRange = (settings->endMax - endMin) * 4.6566129e-10f;
    float lifeMin = settings->lifeMin;
    unsigned int color = settings->color;
    float lifeRange = (settings->lifeMax - lifeMin) * 4.6566129e-10f;
    float speedMin = settings->speedMin;
    float speedRange = (settings->speedMax - speedMin) * 4.6566129e-10f;
    float heightMin = emitter->heightMin;
    float heightRange = (1.0f - heightMin) * 4.6566129e-10f;
    float tiltMin = -settings->tilt;
    float tiltRange = (settings->tilt + settings->tilt) * 4.6566129e-10f;
    float spinMin = settings->spinMin;
    float spinRange = (settings->spinMax - spinMin) * 4.6566129e-10f;
    float value_2C = settings->value_2C;
    float value_40 = settings->value_40;
    float fadeRate = 1.0f / settings->fadeTime;
    float fade_18 = settings->fade_18;
    float value_10 = emitter->value_10;
    float hold = settings->hold;
    float x = emitter->center.x;
    float y = emitter->center.y;
    float z = emitter->center.z;
    float time = age;
    float seed = rand();
    int count;

    while (wanted > 0) {
        Particle *particles = func_09F6B0(&count, handle, wanted);
        Particle *particle;
        Particle *last;

        if (count == 0) {
            break;
        }
        last = particles + count;
        for (particle = particles; particle != last; particle++) {
            float startSeed = NextRandom(seed);
            float start = startMin + startRange * startSeed;
            float endSeed = NextRandom(startSeed);
            float end = endMin + endRange * endSeed;
            float lifeSeed = NextRandom(endSeed);
            float life = lifeMin + lifeRange * lifeSeed;
            float speedSeed = NextRandom(lifeSeed);
            float speed = speedMin + speedRange * speedSeed;
            float heightSeed = NextRandom(speedSeed);
            float height = heightMin + heightRange * heightSeed;
            float angleSeed = NextRandom(heightSeed);
            float angle = angleSeed * 2.9258362e-09f + -3.1415927f;
            float tiltSeed = NextRandom(angleSeed);
            float tilt = tiltMin + tiltRange * tiltSeed;
            float turnSeed = NextRandom(tiltSeed);
            float turn = turnSeed * 2.9258362e-09f + -3.1415927f;
            float spin, cosine, sine, ring, turnCosine, turnSine, rate, dx, dz, vx, vy, vz;

            seed = NextRandom(turnSeed);
            spin = spinMin + spinRange * seed;
            cosine = cosf(angle);
            sine = SineFromCosine(angle, cosine);
            ring = Sqrt(1.0f - height * height);
            dx = cosine * ring;
            dz = sine * ring;
            turnCosine = cosf(turn);
            rate = 1.0f / life;
            turnSine = SineFromCosine(turn, turnCosine);
            vx = dx * speed;
            vy = height * speed;
            vz = dz * speed;
            Set3(&particle->pos, x + vx * time, y + vy * time, z + vz * time);
            particle->value_3C = value_2C;
            particle->age = 1.0f - time * rate;
            particle->hold = 1.0f - hold / life;
            particle->turnCosine = turnCosine;
            particle->turnSine = turnSine;
            particle->size = end;
            particle->color = color;
            particle->fadeRate = fadeRate;
            particle->fade = 1.0f - time * fadeRate;
            particle->value_50 = value_40;
            particle->fade_14 = fade_18;
            particle->value_54 = value_10;
            particle->rate = rate;
            Set3(&particle->velocity, vx, vy, vz);
            particle->shrink = start - end;
            particle->spin = spin;
            particle->tilt = tilt;
            time += step;
        }
        wanted -= count;
    }
}
