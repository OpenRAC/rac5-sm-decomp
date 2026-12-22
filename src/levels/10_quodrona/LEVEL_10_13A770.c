/* RAC5 role
 * Symbol: func_13A770
 * Name: SteerTowardTarget
 * Kind: descriptive
 * Subsystem: Enemies / Steering
 * Confidence: medium
 * Behavior: Runs the common state update, changes to state 11 when the actor
 *   must leave and its distance is below 0, and to state 15 when it has no
 *   target. Otherwise it gets the wanted direction and distance from
 *   func_13BD88 and moves the x and z parts of the forward vector toward it
 *   with two damped springs whose speed is limited. It normalizes the forward
 *   vector, rebuilds the right and up vectors, forgets a target that has one
 *   of the flags 0x40E, and sets a 60 frame timer and a ready flag when the
 *   actor faces the target closely enough within range.
 * Evidence: func_138438 takes the state number, as in LEVEL_01_13B750, and
 *   func_13BD88 writes the direction and the distance. The spring constants
 *   come from D_00224538 and the range and cosine limits from D_00224518.
 *   Which enemy uses this body is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x13A770; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x13A770 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    char pad30[0x40];
    float distance;
} Actor;

typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Target;

typedef struct {
    char pad00[0x1C];
    float rateX;
    float rateZ;
    char pad24[0x48];
    Target *target;
    char pad70[0x74];
    int timer;
    char padE8[0xA];
    unsigned char leaving;
    char padF3;
    unsigned char ready;
} Brain;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringTuning;

typedef struct {
    float range;
    float cosine;
} AttackTuning;

typedef struct {
    float step;
} Clock;

extern Clock D_001F829C;
extern SpringTuning D_00224538;
extern AttackTuning D_00224518;
extern Vec3 D_00220E08;
extern float sqrtf(float x);
extern void func_138438(Actor *actor, int state, int force);
extern void func_13B710(Actor *actor, Brain *brain);
extern int func_13BD88(Actor *actor, Brain *brain, float *direction, float *distance);

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_001F829C.step * 59.998802185058594f);
    int most = 2;
    int count = *Min(&steps, &most);
    int i;
    float next;

    for (i = 0; i < count; i++) {
        next = (target - *value) * stiffness - *rate * damping;
        *rate = next;
        if (next > limit)
            *rate = limit;
        else if (next < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static inline void Cross(Vec4 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Cross4(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void NormalizeFlat(Vec4 *v)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 2.384185791015625e-07f)
        return;
    scale = 1.0f / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static inline float DotFlat(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->z * b->z;
}

void func_13A770(Actor *actor, Brain *brain)
{
    Vec4 wanted;
    float distance;
    const AttackTuning *attack;

    func_13B710(actor, brain);
    attack = &D_00224518;
    if (actor->distance < 0.0f && brain->leaving) {
        func_138438(actor, 11, 0);
        return;
    }
    if (--brain->timer < 0)
        brain->timer = 0;
    if (brain->target == 0) {
        func_138438(actor, 15, 0);
        return;
    }
    func_13BD88(actor, brain, &wanted.x, &distance);
    Spring(&actor->forward.x, &brain->rateX, wanted.x, D_00224538.stiffness, D_00224538.damping, D_00224538.limit);
    actor->forward.y = 0.0f;
    Spring(&actor->forward.z, &brain->rateZ, wanted.z, D_00224538.stiffness, D_00224538.damping, D_00224538.limit);
    NormalizeFlat(&actor->forward);
    Cross(&actor->right, &D_00220E08, &actor->forward);
    Cross4(&actor->up, &actor->forward, &actor->right);
    if (brain->target != 0 && (brain->target->flags & 0x40E))
        brain->target = 0;
    if (DotFlat(&actor->forward, &wanted) >= attack->cosine && distance <= attack->range) {
        if (brain->timer == 0) {
            brain->ready = 1;
            brain->timer = 60;
        }
    }
}
