/* RAC5 role
 * Symbol: func_0CE948
 * Name: EmitConeParticles
 * Kind: descriptive
 * Subsystem: Effects / Particle emitters
 * Confidence: high
 * Behavior: Emits particles at a fixed rate from a point that moves along
 *   with them. The rate of the settings is added to a running amount for each
 *   call and the whole part of it is the number of new particles. Every
 *   particle starts in a random direction inside a cone around the given axis,
 *   with random speed, life, start and end size, turn, damping and two random
 *   colours taken from the ranges in the settings. The start point is moved a
 *   little after every particle so that a burst does not start in one place.
 *   It stops when no particle can be allocated.
 * Evidence: func_085620 allocates the particle with the list and the texture
 *   of the settings, and func_0D1B40 is stored as its update function and
 *   reads the same fields. func_100988 mixes two colours. The rate is scaled
 *   by one thirtieth, so it seems to be given per second. The callers are
 *   effects at LEVEL_01 0x17B288, 0x1C0798, 0x1C24E0 and 0x1C3F30.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0CE948; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0CE948 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 velocity;
    int pad0C;
    float turnSine;
    float turnCosine;
    float startSize;
    float endSize;
    float lift;
    float damping;
    float age;
    float ageStep;
    unsigned int startColor;
    unsigned int endColor;
} Motion;

typedef struct Particle {
    void (*update)(struct Particle *particle);
    char pad04[4];
    unsigned int color;
    Vec3 position;
    float size;
    float sine;
    float cosine;
    Motion motion;
} Particle;

typedef struct {
    unsigned int startColor[2];
    unsigned int endColor[2];
    int life[2];
    float speed[2];
    float rate;
    float startSize[2];
    float endSize[2];
    float turn[2];
    float spread;
    float damping[2];
    unsigned char list;
    unsigned char texture;
} Settings;

typedef struct {
    unsigned short id;
    unsigned short pad02;
} Texture;

extern Texture D_0023F540[];

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern Particle *func_085620(int kind, int mode, unsigned short id, int flag, int unused);
extern void func_0D1B40(Particle *particle);
extern unsigned int func_100988(unsigned int from, unsigned int to, float ratio);
extern unsigned int func_18A360(float value);

static inline float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static inline float RandomScaled(float scale)
{
    return scale * Random();
}

static inline float RandomRange(float low, float high)
{
    return low + RandomScaled(high - low);
}

static inline int RandomBelow(int range)
{
    return range ? rand() % range : 0;
}

static inline int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float SinFromCos(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static inline void SetTurn(float *sine, float *cosine, float angle)
{
    float c = cosf(angle);

    *sine = SinFromCos(angle, c);
    *cosine = c;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f) {
        return;
    }
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *in, float scale)
{
    out->x += in->x * scale;
    out->y += in->y * scale;
    out->z += in->z * scale;
}

static inline void Add(Vec3 *out, const Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

void func_0CE948(const Vec3 *position, const Vec3 *axis, const Settings *settings, float *amount)
{
    unsigned int count;
    unsigned int i;
    Vec3 point;
    Vec3 side;
    Vec3 other;

    *amount += settings->rate * 0.033333335f;
    count = func_18A360(*amount);
    if (count == 0) {
        return;
    }
    *amount -= count;
    Copy(&point, position);
    if (axis->y <= axis->x && axis->z <= axis->x) {
        Set(&side, 0.0f, 0.0f, 1.0f);
    } else {
        Set(&side, 1.0f, 0.0f, 0.0f);
    }
    Cross(&other, &side, axis);
    Normalize(&other);
    Cross(&side, axis, &other);
    for (i = 0; i < count; i++) {
        Particle *particle = func_085620(settings->list, 3, D_0023F540[settings->texture].id, 0, 0);
        Motion *motion;
        Vec3 step;
        float angle;
        float sine;
        float turn;
        float size;
        float spread;
        float around;

        if (particle == 0) {
            break;
        }
        particle->update = func_0D1B40;
        Copy(&particle->position, &point);
        angle = RandomRange(-3.1415927f, 3.1415927f);
        SetTurn(&particle->sine, &particle->cosine, angle);
        motion = &particle->motion;
        spread = RandomScaled(settings->spread);
        Scale(&motion->velocity, axis, cosf(spread));
        sine = sinf(spread);
        around = RandomScaled(6.2831855f);
        AddScaled(&motion->velocity, &side, cosf(around) * sine);
        AddScaled(&motion->velocity, &other, sinf(around) * sine);
        Scale(&motion->velocity, &motion->velocity, RandomRange(settings->speed[0], settings->speed[1]));
        motion->lift = sqrtf(motion->velocity.x * motion->velocity.x + motion->velocity.z * motion->velocity.z);
        motion->age = 0.0f;
        motion->pad0C = 0;
        motion->ageStep = 1.0f / RandomInt(settings->life[0], settings->life[1]);
        turn = RandomRange(settings->turn[0], settings->turn[1]);
        SetTurn(&motion->turnSine, &motion->turnCosine, turn);
        size = RandomRange(settings->startSize[0], settings->startSize[1]);
        motion->startSize = size;
        particle->size = size;
        motion->endSize = RandomRange(settings->endSize[0], settings->endSize[1]);
        motion->damping = RandomRange(settings->damping[0], settings->damping[1]);
        motion->startColor = func_100988(settings->startColor[0], settings->startColor[1], Random());
        particle->color = motion->startColor;
        motion->endColor = func_100988(settings->endColor[0], settings->endColor[1], Random());
        Scale(&step, &motion->velocity, 1.0f / count);
        Add(&point, &step);
    }
}
