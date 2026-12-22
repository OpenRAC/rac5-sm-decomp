/* RAC5 role
 * Symbol: func_0FBF98
 * Name: EmitConeParticlesAlongPath
 * Kind: descriptive
 * Subsystem: Particles / Emitter
 * Confidence: high
 * Behavior: Requests particles from a group in runs until the wanted number
 *   is reached or no slot is free. For every particle it draws a start
 *   distance, size, lifetime, speed, brightness, cone angle and turn angle
 *   from one random seed and turns the local cone direction by the matrix of
 *   the burst. The start point moves along the path between two points as the
 *   age grows by the given step; each particle is then moved ahead by the rest
 *   of the frame, with gravity, and gets its colour scaled by the brightness.
 * Evidence: The factors 16807, 127773 and 2836 form a minimal standard
 *   random generator, func_123DF0 multiplies a vector by a matrix, and
 *   func_0973B0 returns the first free particle and the size of the run. The
 *   effect that uses this body is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0FBF98; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0FBF98 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float sizeLow;
    float sizeHigh;
    float lifeLow;
    float lifeHigh;
    float speedLow;
    float speedHigh;
    float brightLow;
    float brightHigh;
    float gravity;
    char pad24[4];
    unsigned int colour;
} Style;

typedef struct {
    Vec3 from;
    Vec3 to;
    float startLow;
    float startHigh;
    float cosineLow;
    float cosineHigh;
    float angleLow;
    float angleHigh;
    void *basis;
    Style *style;
} Burst;

typedef struct {
    float life;
    float decay;
    Vec3 position;
    Vec3 velocity;
    unsigned int colour;
    float size;
    Style *style;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float fabsf(float x);
extern float sqrtf(float x);
extern Particle *func_0973B0(int *count, int group, int requested);
extern void func_123DF0(Vec4 *out, void *basis, Vec4 *in);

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

static inline void ConeDirection(Vec4 *out, float cosine, float angle)
{
    float c = cosf(angle);
    float s = SineOf(angle, c);
    float r = Sqrt(1.0f - cosine * cosine);

    out->x = c * r;
    out->y = s * r;
    out->z = cosine;
}

void func_0FBF98(int group, Burst *burst, int requested, float age, float step)
{
    Vec4 local;
    Vec4 direction;
    int count;
    Style *style = burst->style;
    float startLow = burst->startLow;
    float startStep = (burst->startHigh - startLow) * 4.656612873077393e-10f;
    float sizeLow = style->sizeLow;
    float sizeStep = (style->sizeHigh - sizeLow) * 4.656612873077393e-10f;
    float lifeLow = style->lifeLow;
    float lifeStep = (style->lifeHigh - lifeLow) * 4.656612873077393e-10f;
    float speedLow = style->speedLow;
    float speedStep = (style->speedHigh - speedLow) * 4.656612873077393e-10f;
    float brightLow = style->brightLow;
    float brightStep = (style->brightHigh - brightLow) * 4.656612873077393e-10f;
    float cosineLow = burst->cosineLow;
    float cosineStep = (burst->cosineHigh - cosineLow) * 4.656612873077393e-10f;
    float angleLow = burst->angleLow;
    float angleStep = (burst->angleHigh - angleLow) * 4.656612873077393e-10f;
    float red = (float)(style->colour & 0xFF);
    float green = (float)((style->colour >> 8) & 0xFF);
    float blue = (float)((style->colour >> 16) & 0xFF);
    unsigned int alpha = style->colour >> 24;
    float time = age;
    float originX = burst->from.x;
    float originY = burst->from.y;
    float originZ = burst->from.z;
    float pathX = burst->to.x - originX;
    float pathY = burst->to.y - originY;
    float pathZ = burst->to.z - originZ;
    void *basis = burst->basis;
    float seed = (float)rand();

    do {
        Particle *particle = func_0973B0(&count, group, requested);
        Particle *end;

        if (count == 0)
            break;
        end = particle + count;
        for (; particle != end; particle++) {
            float start;
            float size;
            float life;
            float speed;
            float bright;
            float cosine;
            float angle;
            float random = seed;
            float decay;
            float rest;
            float pointX;
            float pointY;
            float pointZ;
            float positionX;
            float positionY;
            float positionZ;
            float velocityX;
            float velocityY;
            float velocityZ;

            start = startLow + startStep * random;
            random = NextSeed(random);
            size = sizeLow + sizeStep * random;
            random = NextSeed(random);
            life = lifeLow + lifeStep * random;
            random = NextSeed(random);
            speed = speedLow + speedStep * random;
            random = NextSeed(random);
            bright = brightLow + brightStep * random;
            random = NextSeed(random);
            cosine = cosineLow + cosineStep * random;
            random = NextSeed(random);
            angle = angleLow + angleStep * random;
            seed = random;
            ConeDirection(&local, cosine, angle);
            func_123DF0(&direction, basis, &local);
            rest = 1.0f - time;
            velocityX = direction.x * speed;
            velocityY = direction.y * speed - rest * style->gravity;
            velocityZ = direction.z * speed;
            pointX = originX + pathX * time;
            pointY = originY + pathY * time;
            pointZ = originZ + pathZ * time;
            positionX = pointX + direction.x * start + velocityX * rest;
            positionY = pointY + direction.y * start + velocityY * rest;
            positionZ = pointZ + direction.z * start + velocityZ * rest;
            decay = 1.0f / life;
            particle->size = size;
            particle->style = style;
            particle->decay = decay;
            Set(&particle->position, positionX, positionY, positionZ);
            Set(&particle->velocity, velocityX, velocityY, velocityZ);
            particle->life = 1.0f - rest * decay;
            particle->colour = (alpha << 24) | ((int)(bright * blue) << 16) | ((int)(bright * green) << 8)
                             | (int)(bright * red);
            time += step;
        }
        requested -= count;
    } while (requested > 0);
}
