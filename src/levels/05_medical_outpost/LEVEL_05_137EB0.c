/* RAC5 role
 * Symbol: func_137EB0
 * Name: UpdateScoutHeading
 * Kind: inferred
 * Subsystem: Companion / Steering
 * Confidence: medium
 * Behavior: One frame of a following actor: leaves the state when its
 *   distance field is negative and the leaving flag is set, otherwise turns
 *   its forward vector toward the forward vector of D_00220E40 with two damped
 *   springs, rebuilds its right and up vectors, moves it and searches for a
 *   target. When the found target is nearer than the attack range, state 12 is
 *   requested. Nothing is returned.
 * Evidence: The springs use the stiffness, damping and limit in D_0020A3B8,
 *   func_1391F0 moves the actor, func_135DB8 returns the target and its
 *   distance, and func_135F18 receives state 11 or 12. The gameplay name of
 *   the actor is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x137EB0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x137EB0 */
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
    Vec4 position;
    char pad40[0x30];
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
    char pad70[0x6C];
    float reach;
    char padE0[0x12];
    unsigned char leaving;
} Brain;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringTuning;

typedef struct {
    char pad00[0x20];
    Vec4 forward;
} Leader;

typedef struct {
    float range;
    float cosine;
} AttackTuning;

typedef struct {
    float step;
} Clock;

extern Clock D_001DE61C;
extern SpringTuning D_0020A3B8;
extern AttackTuning D_0020A398;
extern Leader D_00220E40;
extern Vec3 D_00206D88;
extern float sqrtf(float x);
extern void func_135F18(Actor *actor, int state, int force);
extern void func_1391F0(Actor *actor, Brain *brain);
extern Target *func_135DB8(float *position, float *distance, float reach);

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_001DE61C.step * 59.998802185058594f);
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

void func_137EB0(Actor *actor, Brain *brain)
{
    float distance;
    Leader *leader;
    const AttackTuning *attack;

    if (actor->distance < 0.0f && brain->leaving) {
        func_135F18(actor, 11, 0);
        return;
    }
    leader = &D_00220E40;
    Spring(&actor->forward.x, &brain->rateX, leader->forward.x, D_0020A3B8.stiffness, D_0020A3B8.damping, D_0020A3B8.limit);
    actor->forward.y = 0.0f;
    Spring(&actor->forward.z, &brain->rateZ, leader->forward.z, D_0020A3B8.stiffness, D_0020A3B8.damping, D_0020A3B8.limit);
    NormalizeFlat(&actor->forward);
    Cross(&actor->right, &D_00206D88, &actor->forward);
    Cross4(&actor->up, &actor->forward, &actor->right);
    func_1391F0(actor, brain);
    brain->target = func_135DB8(&actor->position.x, &distance, brain->reach);
    attack = &D_0020A398;
    if (brain->target != 0 && distance < attack->range)
        func_135F18(actor, 12, 0);
}
