/* RAC5 role
 * Symbol: func_121568
 * Name: EmitRingedBeam
 * Kind: descriptive
 * Subsystem: Particles / Beam
 * Confidence: high
 * Behavior: Emits one beam particle from the given emitter. The start is the
 *   given point moved back along the direction by the emitter length. The
 *   particle gets an orthonormal basis around the direction, its start twice,
 *   its target, an age of 1 and its end point one length ahead. It then
 *   receives a random turn with a random sign, stored as sine and cosine, a
 *   random speed, and two rings, each with a random place on a circle of
 *   random radius and a random phase relative to the turn.
 * Evidence: func_080558 is the allocator that returns new records and their
 *   count, func_0EBEC0 builds two axes from a direction. All ranges come from
 *   the settings record of the emitter. The caller LEVEL_15:0x1350C0 passes
 *   the beam emitter, a point, a direction and a random target. What the two
 *   rings look like is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x121568, LEVEL_21.REL + 0x121568; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x121568 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0xC];
    float scale;
    char pad10[0x1C];
    float speedMin;
    float speedMax;
    float angleMin;
    float angleMax;
    float radiusMin;
    float radiusMax;
    float phaseMin;
    float phaseMax;
} Settings;

typedef struct {
    char pad00[0x38];
    Settings *settings;
    char pad3C[8];
    float length;
} Emitter;

typedef struct {
    float x;
    float y;
    float cosine;
    float sine;
} Ring;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 direction;
    Vec3 origin;
    Vec3 start;
    float age;
    Vec3 target;
    Vec3 end;
    int voice;
    float cosine;
    float sine;
    float speed;
    Ring rings[2];
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_080558(int *out, Emitter *emitter, int count);
extern void func_0EBEC0(Vec3 *right, Vec3 *up, const Vec3 *direction);

static inline void MulAdd(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * 4.656612873077393e-10f);
}

static inline float SineOf(float angle, float cosine)
{
    float square = 1.0f - cosine * cosine;
    float sine = sqrtf(square);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static inline void SetRotation(float *outSine, float *outCosine, float angle)
{
    float cosine = cosf(angle);
    float sine = SineOf(angle, cosine);

    *outSine = sine;
    *outCosine = cosine;
}

static inline float WrapAngle(float angle)
{
    if (angle > 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    else if (angle < -3.1415927410125732f)
        angle += 6.2831854820251465f;
    return angle;
}

void func_121568(Emitter *emitter, const Vec3 *position, const Vec3 *direction, const Vec3 *target)
{
    Settings *settings = emitter->settings;
    int created;
    Particle *p;

    p = func_080558(&created, emitter, 1);
    if (created != 0) {
        float length = emitter->length;
        Vec3 start;
        float angle;
        int bits;
        int sign;
        int turnSign;
        unsigned int i;

        MulAdd(&start, position, direction, -length);
        p->age = 1.0f;
        p->voice = 0;
        func_0EBEC0(&p->right, &p->up, direction);
        Copy(&p->direction, direction);
        Copy(&p->start, &start);
        Copy(&p->origin, &start);
        Copy(&p->target, target);
        bits = rand() >> 15;
        turnSign = (bits & 1) * 2;
        angle = RandRange(settings->angleMin, settings->angleMax) * (float)(1 - turnSign);
        p->speed = settings->scale * RandRange(settings->speedMin, settings->speedMax);
        SetRotation(&p->sine, &p->cosine, angle);
        sign = 1 - (bits & 2);
        for (i = 0; i < 2; i++) {
            float turn = RandRange(-3.1415927410125732f, 3.1415927410125732f);
            float phase = RandRange(settings->phaseMin, settings->phaseMax) * (float)sign;
            float radius = settings->scale * RandRange(settings->radiusMin, settings->radiusMax);
            float cosine = cosf(turn);
            float sine = SineOf(turn, cosine);

            p->rings[i].x = cosine * radius;
            p->rings[i].y = sine * radius;
            SetRotation(&p->rings[i].sine, &p->rings[i].cosine, WrapAngle(phase - angle));
        }
        MulAdd(&p->end, &p->start, &p->direction, length);
    }
}
