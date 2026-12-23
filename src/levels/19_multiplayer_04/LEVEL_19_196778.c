/* RAC5 role
 * Symbol: func_196778
 * Name: EmitSparksAlongSegment
 * Kind: descriptive
 * Subsystem: Particles / Emitter
 * Confidence: high
 * Behavior: Requests particles from a group in runs until the wanted number
 *   is reached or no slot is free. For every particle it draws a life, size,
 *   start distance, direction and speed from the random generator, places it
 *   at the point of the segment for the current time, moved by the common
 *   drift for the rest of the step, and gives it the drift, gravity and its
 *   own velocity. The z part of the path is added to the y position. Returns
 *   nothing.
 * Evidence: Sibling of the accepted LEVEL_03:0x0FBF98 with the same
 *   generator and particle request func_088678. The caller LEVEL_03:0x1786F8
 *   passes a spark style, a segment, a direction, the number of particles and
 *   the time and step. The meaning of the style fields is inferred from their
 *   use.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x196778; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x196778 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float lifeLow;
    char pad04[4];
    float sizeLow;
    char pad0C[0x10];
    float speedLow;
    char pad20[4];
    float gravity;
    float lifeStep;
    float sizeStep;
    char pad30[0x14];
    float speedStep;
} Style;

typedef struct {
    Vec3 from;
    Vec3 to;
    float spreadLow;
    float spreadHigh;
    float spreadStep;
} Segment;

typedef struct {
    float life;
    Vec3 position;
    Style *style;
    float decay;
    Vec3 velocity;
    float size;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float fabsf(float x);
extern float sqrtf(float x);
extern Particle *func_088678(int *count, int group, int requested);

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

void func_196778(int group, Style *style, Segment *segment, Vec3 *drift, int requested, float age, float step)
{
    int count;
    float lifeLow = style->lifeLow;
    float lifeStep = style->lifeStep;
    float sizeLow = style->sizeLow;
    float sizeStep = style->sizeStep;
    float speedLow = style->speedLow;
    float speedStep = style->speedStep;
    float spreadLow = segment->spreadLow;
    float spreadStep = segment->spreadStep;
    float originX = segment->from.x;
    float originY = segment->from.y;
    float originZ = segment->from.z;
    float pathX = segment->to.x - originX;
    float pathY = segment->to.y - originY;
    float pathZ = segment->to.z - originZ;
    float time = age;
    float seed = (float)rand();

    while (requested > 0) {
        Particle *first = func_088678(&count, group, requested);
        Particle *particle;
        Particle *end;

        if (count == 0)
            break;
        end = first + count;
        for (particle = first; particle != end; particle++) {
            float random = seed;
            float rest;
            float positionX;
            float positionY;
            float positionZ;
            float velocityX;
            float velocityY;
            float velocityZ;
            float decay;
            float size;
            float spread;
            float speed;
            float cosine;
            float angle;
            float c;
            float s;
            float r;
            float x;
            float y;

            random = NextSeed(random);
            decay = 1.0f / (lifeLow + lifeStep * random);
            particle->decay = decay;
            rest = 1.0f - time;
            positionX = originX + pathX * time;
            positionY = originY + pathY * time;
            positionY += pathZ * time;
            positionZ = originZ;
            velocityX = drift->x;
            velocityY = drift->y;
            velocityZ = drift->z;
            positionX += velocityX * rest;
            positionY += velocityY * rest;
            positionZ += velocityZ * rest;
            velocityY += style->gravity * rest;
            random = NextSeed(random);
            size = sizeLow + sizeStep * random;
            random = NextSeed(random);
            spread = spreadLow + spreadStep * random;
            random = NextSeed(random);
            cosine = random * 9.313225746154785e-10f + -1.0f;
            random = NextSeed(random);
            angle = random * 2.925836239953128e-09f + -3.1415927410125732f;
            c = cosf(angle);
            s = SineOf(angle, c);
            r = Sqrt(1.0f - cosine * cosine);
            x = c * r;
            y = s * r;
            positionX += x * spread;
            positionY += y * spread;
            positionZ += cosine * spread;
            random = NextSeed(random);
            speed = speedLow + speedStep * random;
            seed = random;
            velocityX += x * speed;
            velocityY += y * speed;
            velocityZ += cosine * speed;
            particle->style = style;
            particle->size = size;
            Set(&particle->position, positionX, positionY, positionZ);
            particle->life = 1.0f - rest * decay;
            Set(&particle->velocity, velocityX, velocityY, velocityZ);
            time += step;
        }
        requested -= count;
    }
}
