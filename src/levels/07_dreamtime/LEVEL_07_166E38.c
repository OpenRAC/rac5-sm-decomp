/* RAC5 role
 * Symbol: func_166E38
 * Name: EmitGatheringSparks
 * Kind: descriptive
 * Subsystem: Dreamtime / Enemy effects
 * Confidence: medium
 * Behavior: Creates up to three particles at random points on a small
 *   sphere. Each one gets a start point, a farther target point in the same
 *   direction between 2 and 2.5 units away, a random delay below 0.3, two
 *   colors and a pointer to the center point of the object. It stops when no
 *   particle is free.
 * Evidence: func_095938 returns a new particle and func_1665C0 becomes its
 *   update function; it waits for the delay and then advances the stored time.
 *   Two accepted state functions call it while an object is held. What it
 *   looks like in the game is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x166E38; one complete USA placement
 */

/* LEVEL_07.REL:0x166E38 */
typedef struct {
    float x, y, z;
} Vec3;

typedef union {
    unsigned int value;
    unsigned char channels[4];
} Color;

typedef struct {
    Vec3 target;
    float time;
    Vec3 start;
    Color startColor;
    Color endColor;
    float delay;
    float rate;
    Vec3 *center;
    unsigned char started;
    unsigned char active;
} Motion;

typedef struct Particle Particle;

struct Particle {
    void (*update)(Particle *particle);
    unsigned char kind;
    unsigned char visible;
    char pad06[2];
    Color color;
    Vec3 position;
    float scale;
    Color baseColor;
    Vec3 velocity;
    float baseScale;
    Motion motion;
};

typedef struct {
    char pad00[0xCC];
    Vec3 center;
} Info;

typedef struct {
    char pad00[0x58];
    Info *info;
} Object;

typedef struct {
    char pad00[0x1C];
    unsigned short texture;
} Resources;

extern Color D_0021B9E0;
extern Color D_0021B9E4;
extern Resources D_002AD6C0;
extern void func_1665C0(Particle *particle);
extern void func_1668E0(Object *object, Vec3 *out);
extern void *func_095938(int priority, int blend, unsigned int texture, int kind, int flag);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Range(float low, float size)
{
    return (float)rand() * 4.656612873077393e-10f * size + low;
}

static __inline__ float Sine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void RandomDirection(Vec3 *v)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    v->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-9f - 3.1415927f;
    cosine = cosf(angle);
    sine = Sine(angle, cosine);
    radius = Sqrt(1.0f - v->z * v->z);
    v->x = cosine * radius;
    v->y = sine * radius;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SetScale(Particle *particle, float scale)
{
    particle->scale = scale;
    particle->baseScale = scale;
}

void func_166E38(Object *object)
{
    Info *info = object->info;
    Vec3 aim;
    float rate = 0.13333334f;
    int i;

    func_1668E0(object, &aim);
    for (i = 0; (unsigned int)i < 3; i++) {
        Particle *particle = func_095938(0, 1, D_002AD6C0.texture, 0, 1);
        Motion *motion = &particle->motion;
        Vec3 direction;
        float distance;

        if (particle == 0) {
            break;
        }
        distance = Range(2.0f, 0.5f);
        particle->visible = 1;
        particle->color = D_0021B9E0;
        particle->baseColor = D_0021B9E0;
        particle->update = func_1665C0;
        SetScale(particle, 0.1f);
        RandomDirection(&direction);
        Scale(&particle->velocity, &direction, 0.5f);
        Scale(&particle->position, &direction, 1.1f);
        motion->time = 0.0f;
        motion->rate = rate;
        motion->delay = Range(0.0f, 0.3f);
        motion->startColor = D_0021B9E0;
        motion->endColor = D_0021B9E4;
        Copy(&motion->start, &particle->position);
        AddScaled(&motion->target, &particle->position, &direction, distance);
        motion->active = 1;
        motion->center = &info->center;
        motion->started = 0;
    }
}
