/* RAC5 role
 * Symbol: func_129918
 * Name: EmitConeParticles
 * Kind: descriptive
 * Subsystem: Particles / Emitter
 * Confidence: high
 * Behavior: Requests particles from an emitter in runs until the wanted
 *   number is reached or no slot is free. For every particle it draws a start
 *   distance, size, lifetime, speed, cone angle, turn angle and one of eight
 *   kinds from one random seed, builds a direction around the axis of the
 *   burst record, and stores position, velocity, remaining life and kind. Each
 *   particle is moved ahead by its own age, which grows by the given step.
 * Evidence: The factors 16807, 127773 and 2836 form a minimal standard
 *   random generator, func_0E6C80 turns an axis, a cosine and an angle into a
 *   direction, and func_07B5E0 returns the first free particle and the size of
 *   the run. The effect that uses this body is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x129918, LEVEL_21.REL + 0x129918; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x129918 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 position;
    float startLow;
    float startHigh;
    Vec3 axis;
    float coneLow;
    float coneHigh;
} Burst;

typedef struct {
    char pad00[8];
    float sizeLow;
    float sizeHigh;
    float lifeLow;
    float lifeHigh;
    float speedLow;
    float speedHigh;
    char pad20[0x48];
    int kinds[8];
} Style;

typedef struct {
    char pad00[0x14];
    Style *style;
} Emitter;

typedef struct {
    float life;
    float decay;
    Vec3 position;
    Vec3 velocity;
    float size;
    int kind;
} Particle;

extern int rand(void);
extern float fabsf(float x);
extern Particle *func_07B5E0(int *count, Emitter *emitter, int requested);
extern void func_0E6C80(Vec3 *out, Vec3 *axis, float cosine, float angle);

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

void func_129918(Emitter *emitter, Burst *burst, int requested, float age, float step)
{
    Vec3 direction;
    int count;
    Style *style = emitter->style;
    float startLow = burst->startLow;
    float startStep = (burst->startHigh - startLow) * 4.656612873077393e-10f;
    float sizeLow = style->sizeLow;
    float sizeStep = (style->sizeHigh - sizeLow) * 4.656612873077393e-10f;
    float lifeLow = style->lifeLow;
    float lifeStep = (style->lifeHigh - lifeLow) * 4.656612873077393e-10f;
    float speedLow = style->speedLow;
    float speedStep = (style->speedHigh - speedLow) * 4.656612873077393e-10f;
    float coneLow = burst->coneLow;
    float coneStep = (burst->coneHigh - coneLow) * 4.656612873077393e-10f;
    float time = age;
    float originX = burst->position.x;
    float originY = burst->position.y;
    float originZ = burst->position.z;
    float seed = (float)rand();

    do {
        Particle *particle = func_07B5E0(&count, emitter, requested);
        Particle *end;

        if (count == 0)
            break;
        end = particle + count;
        for (; particle != end; particle++) {
            float seedSize = NextSeed(seed);
            float seedLife = NextSeed(seedSize);
            float seedSpeed = NextSeed(seedLife);
            float seedCone = NextSeed(seedSpeed);
            float seedAngle = NextSeed(seedCone);
            float seedKind = NextSeed(seedAngle);
            float start = startLow + startStep * seed;
            float size = sizeLow + sizeStep * seedSize;
            float life = lifeLow + lifeStep * seedLife;
            float speed = speedLow + speedStep * seedSpeed;
            int kind = (int)(seedKind * 7.450580596923828e-09f) & 7;
            float decay;
            float positionX;
            float positionY;
            float positionZ;
            float velocityX;
            float velocityY;
            float velocityZ;

            seed = seedKind;
            func_0E6C80(&direction, &burst->axis, coneLow + coneStep * seedCone,
                        seedAngle * 2.925836239953128e-09f + -3.1415927410125732f);
            velocityX = direction.x * speed;
            velocityY = direction.y * speed;
            velocityZ = direction.z * speed;
            positionX = originX + direction.x * start + velocityX * time;
            positionY = originY + direction.y * start + velocityY * time;
            positionZ = originZ + direction.z * start + velocityZ * time;
            decay = 1.0f / life;
            particle->size = size;
            particle->life = 1.0f - time * decay;
            particle->decay = decay;
            Set(&particle->position, positionX, positionY, positionZ);
            Set(&particle->velocity, velocityX, velocityY, velocityZ);
            particle->kind = style->kinds[kind];
            time += step;
        }
        requested -= count;
    } while (requested > 0);
}
