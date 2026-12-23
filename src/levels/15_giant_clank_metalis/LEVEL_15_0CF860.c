/* RAC5 role
 * Symbol: func_0CF860
 * Name: EmitTurnedConeParticles
 * Kind: descriptive
 * Subsystem: Particles / Emitter
 * Confidence: high
 * Behavior: Requests particles from a group in runs until the wanted number
 *   is reached or no slot is free. For every particle it draws a start
 *   distance, two sizes, a life, a speed, a direction inside a cone, two
 *   angles and a stretch value from the random generator. It turns the
 *   direction by the basis of the cone, places the particle along it from the
 *   origin, adds the common drift to the velocity and stores the cosine and
 *   sine of both angles. The height follows the stretch value only when the
 *   style asks for it. Returns nothing.
 * Evidence: Same generator, particle request and cone direction as the
 *   accepted LEVEL_03:0x0FBF98. func_0EA938 multiplies a vector by a 3x3
 *   matrix. The names of the style fields are inferred from the particle
 *   fields they fill.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0CF860, LEVEL_21.REL + 0x0CF860; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0CF860 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float sizeStartLow;
    float sizeStartHigh;
    float sizeEndLow;
    float sizeEndHigh;
    float lifeLow;
    float lifeHigh;
    float speedLow;
    float speedHigh;
    float drag;
    float turnRange;
    unsigned int color;
    float stretchLow;
    float stretchHigh;
    unsigned char stretched;
} Style;

typedef struct {
    Vec3 basis[3];
    Vec3 origin;
    float coneCosine;
    float startLow;
    float startHigh;
    const Style *style;
    Vec3 drift;
} Cone;

typedef struct {
    float life;
    float decay;
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float drag;
    float sizeEnd;
    float sizeRange;
    float angleCosine;
    float angleSine;
    float turnCosine;
    float turnSine;
    float alpha;
    float width;
    float height;
} Particle;

extern int rand(void);
extern void *memset(void *out, int value, unsigned int size);
extern float cosf(float x);
extern float fabsf(float x);
extern float sqrtf(float x);
extern Particle *func_07B5A8(int *count, int group, int requested);
extern void func_0EA938(Vec3 *out, const Vec3 *basis, const Vec3 *in);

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

void func_0CF860(int group, const Cone *cone, int requested, float age, float step)
{
    Vec3 input;
    Vec3 local;
    Vec3 direction;
    int count;
    float startLow = cone->startLow;
    float startStep = (cone->startHigh - startLow) * 4.656612873077393e-10f;
    float sizeStartLow = cone->style->sizeStartLow;
    float sizeStartStep = (cone->style->sizeStartHigh - sizeStartLow) * 4.656612873077393e-10f;
    float sizeEndLow = cone->style->sizeEndLow;
    float sizeEndStep = (cone->style->sizeEndHigh - sizeEndLow) * 4.656612873077393e-10f;
    float lifeLow = cone->style->lifeLow;
    float lifeStep = (cone->style->lifeHigh - lifeLow) * 4.656612873077393e-10f;
    float speedLow = cone->style->speedLow;
    float speedStep = (cone->style->speedHigh - speedLow) * 4.656612873077393e-10f;
    float cosineLow = cone->coneCosine;
    float cosineStep = (1.0f - cosineLow) * 4.656612873077393e-10f;
    float turnLow = -cone->style->turnRange;
    float turnStep = (cone->style->turnRange + cone->style->turnRange) * 4.656612873077393e-10f;
    float stretchLow = cone->style->stretchLow;
    float stretchStep = (cone->style->stretchHigh - stretchLow) * 4.656612873077393e-10f;
    unsigned int color = cone->style->color & 0xFFFFFF;
    float alpha = (float)((cone->style->color >> 24) & 0xFF) + 0.9f;
    float drag = cone->style->drag;
    unsigned char stretched = cone->style->stretched;
    float originX = cone->origin.x;
    float originY = cone->origin.y;
    float originZ = cone->origin.z;
    float driftX = cone->drift.x;
    float driftY = cone->drift.y;
    float driftZ = cone->drift.z;
    float time = age;
    float seed = (float)rand();

    while (requested > 0) {
        Particle *first = func_07B5A8(&count, group, requested);
        Particle *particle;
        Particle *end;

        if (count == 0)
            break;
        end = first + count;
        for (particle = first; particle != end; particle++) {
            float random = seed;
            float start;
            float sizeStart;
            float sizeEnd;
            float life;
            float speed;
            float cosine;
            float around;
            float turn;
            float angle;
            float stretch;
            float c;
            float s;
            float r;
            float decay;
            float angleCosine;
            float turnCosine;
            float positionX;
            float positionY;
            float positionZ;
            float velocityX;
            float velocityY;
            float velocityZ;

            random = NextSeed(random);
            start = startLow + startStep * random;
            random = NextSeed(random);
            sizeStart = sizeStartLow + sizeStartStep * random;
            random = NextSeed(random);
            sizeEnd = sizeEndLow + sizeEndStep * random;
            random = NextSeed(random);
            life = lifeLow + lifeStep * random;
            random = NextSeed(random);
            speed = speedLow + speedStep * random;
            random = NextSeed(random);
            cosine = cosineLow + cosineStep * random;
            random = NextSeed(random);
            around = random * 2.925836239953128e-09f + -3.1415927410125732f;
            random = NextSeed(random);
            turn = turnLow + turnStep * random;
            random = NextSeed(random);
            angle = random * 2.925836239953128e-09f + -3.1415927410125732f;
            random = NextSeed(random);
            seed = random;
            stretch = stretchLow + stretchStep * random;
            c = cosf(around);
            s = SineOf(around, c);
            r = Sqrt(1.0f - cosine * cosine);
            decay = 1.0f / life;
            memset(&direction, 0, sizeof(direction));
            direction.y = s * r;
            direction.x = c * r;
            direction.z = cosine;
            local = direction;
            input = local;
            func_0EA938(&direction, cone->basis, &input);
            angleCosine = cosf(angle);
            particle->angleSine = SineOf(angle, angleCosine);
            particle->angleCosine = angleCosine;
            turnCosine = cosf(turn);
            particle->turnSine = SineOf(turn, turnCosine);
            particle->turnCosine = turnCosine;
            positionX = originX + direction.x * start;
            positionY = originY + direction.y * start;
            positionZ = originZ + direction.z * start;
            velocityX = direction.x * speed + driftX;
            velocityY = direction.y * speed + driftY;
            velocityZ = direction.z * speed + driftZ;
            particle->life = 1.0f - time * decay;
            particle->decay = decay;
            particle->drag = drag;
            particle->color = color;
            particle->sizeEnd = sizeEnd;
            particle->sizeRange = sizeStart - sizeEnd;
            particle->alpha = alpha;
            particle->width = stretch;
            Set(&particle->position, positionX, positionY, positionZ);
            Set(&particle->velocity, velocityX, velocityY, velocityZ);
            if (stretched)
                particle->height = stretch;
            else
                particle->height = 1.0f;
            time += step;
        }
        requested -= count;
    }
}
