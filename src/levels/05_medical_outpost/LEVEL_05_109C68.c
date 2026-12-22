/* RAC5 role
 * Symbol: func_109C68
 * Name: EmitDirectedSpray
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits a random number of particles along a given direction and
 *   does nothing when none is granted. Each particle starts at a random
 *   distance from the center, slightly raised, and moves along the direction
 *   at a random speed. Its color, start and end size, life and spin are drawn
 *   between the limits of the settings record, and its rotation is drawn
 *   around the heading opposite to the direction. The record receives the
 *   sines and cosines of both angles, the inverse life and the size growth per
 *   unit of life. Returns nothing.
 * Evidence: func_094CB8 is the shared allocator of particle records. One
 *   random seed is advanced for each value with the constants 127773, 16807
 *   and 2836. The two color words of the settings are blended per channel with
 *   a single random value. The meaning of the first settings word, copied
 *   unchanged to the record, is not established; the sibling LEVEL_01:109E18
 *   uses a similar field as gravity.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x109C68; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x109C68 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float gravity;
    float distance;
    float speedMin;
    float speedMax;
    float startMin;
    float startMax;
    float endMin;
    float endMax;
    float turnMin;
    float turnMax;
    float spinMin;
    float spinMax;
    float lifeMin;
    float lifeMax;
    unsigned int colorMin;
    unsigned int colorMax;
    unsigned int countMin;
    unsigned int countMax;
} Settings;

typedef struct {
    Vec3 pos;
    Vec3 velocity;
    float size;
    float life;
    float rate;
    float turnCosine;
    float turnSine;
    float spinSine;
    float spinCosine;
    float growth;
    float gravity;
    unsigned int color;
} Particle;

extern int rand(void);
extern float atan2f(float y, float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_094CB8(int *count, int handle, int wanted);

static __inline__ int RandomIndex(int count)
{
    if (count != 0) {
        return rand() % count;
    }
    return 0;
}

static __inline__ int RandomInt(int low, int high)
{
    if (low == high) {
        return low;
    }
    return low + RandomIndex(high - low);
}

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

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Scale(Vec3 *out, Vec3 *a, float s)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ unsigned int Pack(float blue, float green, float red, float alpha)
{
    return ((int)alpha << 24) | ((int)red << 16) | ((int)green << 8) | (int)blue;
}

void func_109C68(int handle, Vec3 *center, Vec3 *direction, Settings *settings)
{
    int count = RandomInt(settings->countMin, settings->countMax);
    Particle *particle = func_094CB8(&count, handle, count);
    float turnMin;
    float turnRange;
    float distance;
    float speedMin;
    float speedRange;
    float startMin;
    float startRange;
    float endMin;
    float endRange;
    float lifeMin;
    float lifeRange;
    float spinMin;
    float spinRange;
    float blueMin;
    float greenMin;
    float redMin;
    float alphaMin;
    float blueMax;
    float greenMax;
    float redMax;
    float alphaMax;
    float blueRange;
    float greenRange;
    float redRange;
    float alphaRange;
    float heading;
    float seed;
    unsigned int i;

    if (count == 0) {
        return;
    }
    heading = atan2f(-direction->z, -direction->x) - 1.5707964f;
    turnMin = settings->turnMin + heading;
    turnRange = (settings->turnMax - settings->turnMin) * 4.6566129e-10f;
    distance = settings->distance * 4.6566129e-10f;
    speedMin = settings->speedMin;
    speedRange = (settings->speedMax - speedMin) * 4.6566129e-10f;
    startMin = settings->startMin;
    startRange = (settings->startMax - startMin) * 4.6566129e-10f;
    endMin = settings->endMin;
    endRange = (settings->endMax - endMin) * 4.6566129e-10f;
    lifeMin = settings->lifeMin;
    lifeRange = (settings->lifeMax - lifeMin) * 4.6566129e-10f;
    spinMin = settings->spinMin;
    spinRange = (settings->spinMax - spinMin) * 4.6566129e-10f;
    blueMin = settings->colorMin & 0xFF;
    greenMin = (settings->colorMin >> 8) & 0xFF;
    redMin = (settings->colorMin >> 16) & 0xFF;
    alphaMin = (settings->colorMin >> 24) & 0xFF;
    blueMax = settings->colorMax & 0xFF;
    greenMax = (settings->colorMax >> 8) & 0xFF;
    redMax = (settings->colorMax >> 16) & 0xFF;
    alphaMax = (settings->colorMax >> 24) & 0xFF;
    blueRange = (blueMax - blueMin) * 4.6566129e-10f;
    greenRange = (greenMax - greenMin) * 4.6566129e-10f;
    redRange = (redMax - redMin) * 4.6566129e-10f;
    alphaRange = (alphaMax - alphaMin) * 4.6566129e-10f;
    seed = rand();
    for (i = 0; i < count; i++, particle++) {
        float colorSeed = NextRandom(seed);
        float turnSeed = NextRandom(colorSeed);
        float turn = turnMin + turnRange * turnSeed;
        float distanceSeed = NextRandom(turnSeed);
        float away = 0.0f + distance * distanceSeed;
        float speedSeed = NextRandom(distanceSeed);
        float speed = speedMin + speedRange * speedSeed;
        float startSeed = NextRandom(speedSeed);
        float start = startMin + startRange * startSeed;
        float endSeed = NextRandom(startSeed);
        float end = endMin + endRange * endSeed;
        float lifeSeed = NextRandom(endSeed);
        float life = lifeMin + lifeRange * lifeSeed;
        float spin;
        float cosine;
        float sine;
        float rate;

        seed = NextRandom(lifeSeed);
        spin = spinMin + spinRange * seed;
        particle->color = Pack(blueMin + colorSeed * blueRange, greenMin + colorSeed * greenRange, redMin + colorSeed * redRange, alphaMin + colorSeed * alphaRange);
        AddScaled(&particle->pos, center, direction, away);
        particle->pos.y += 0.05f;
        Scale(&particle->velocity, direction, speed);
        turn = WrapAngle(turn);
        cosine = cosf(turn);
        sine = SineFromCosine(turn, cosine);
        particle->turnCosine = cosine;
        particle->turnSine = sine;
        cosine = cosf(spin);
        sine = SineFromCosine(spin, cosine);
        particle->spinSine = sine;
        particle->spinCosine = cosine;
        rate = 1.0f / life;
        particle->size = start;
        particle->life = 1.0f;
        particle->rate = rate;
        particle->growth = (end - start) * rate;
        particle->gravity = settings->gravity;
    }
}
