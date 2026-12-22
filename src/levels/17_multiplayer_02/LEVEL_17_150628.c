/* RAC5 role
 * Symbol: func_150628
 * Name: UpdateChaseMovement
 * Kind: descriptive
 * Subsystem: AI / Movement
 * Confidence: high
 * Behavior: Moves an object that follows a target. If the target is no
 *   longer active the object leaves its current state for state 1. Otherwise
 *   it turns toward the target: its speed is driven to 5 and its direction to
 *   the direction of the target, both with a spring that runs at most two
 *   steps per frame, and it sinks by a small amount. Without a target the
 *   speed is driven to 0. At the end the step is made parallel to the stored
 *   ground normal and added to the position.
 * Evidence: func_14DBD8 gives the position of one special kind of target,
 *   func_150B48 changes the state. The springs use the constants D_001C6E20
 *   for the speed and D_001C6E30 for the direction: stiffness, damping and a
 *   limit for the change per step.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x150628; one complete USA placement
 */

/* LEVEL_17.REL:0x150628 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float stiffness_00;
    float damping_04;
    float limit_08;
} Spring;

typedef struct {
    char pad_00[0x24];
    unsigned int key_24;
} Type;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[4];
    Type *type_40;
    char pad_44[0x64 - 0x44];
    unsigned int flags_64;
} Target;

typedef struct {
    Target *target_00;
    char pad_04[4];
    float speed_08;
    float speed_rate_0C;
    char pad_10[8];
    Vec2 dir_18;
    Vec2 dir_rate_20;
    Vec3 normal_28;
    char pad_34[0x50 - 0x34];
    float frame_time_50;
} Walk;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[9];
    unsigned char state_45;
    char pad_46[0x58 - 0x46];
    Walk *walk_58;
} Obj;

extern const Spring D_001C6E20;
extern const Spring D_001C6E30;

extern float sqrtf(float x);
extern void func_14DBD8(Target *target, Vec3 *out);
extern void func_150B48(Obj *o, unsigned char state, unsigned char next);

static __inline__ const int *MinRef(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int Min(int a, int b)
{
    return *MinRef(&a, &b);
}

static __inline__ void Approach(float *value, float *rate, float target, float stiffness, float damping, float limit, float time)
{
    int count = Min((int)(time * 59.998802f), 2);
    int i;

    for (i = 0; i < count; i++) {
        *rate = (target - *value) * stiffness - *rate * damping;
        if (*rate > limit)
            *rate = limit;
        else if (*rate < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static __inline__ void ApproachSpeed(float *value, float *rate, float target, const Spring *spring, float time)
{
    Approach(value, rate, target, spring->stiffness_00, spring->damping_04, spring->limit_08, time);
}

static __inline__ void ApproachDirection(Vec2 *value, Vec2 *rate, const Vec2 *target, const Spring *spring, float time)
{
    Approach(&value->x, &rate->x, target->x, spring->stiffness_00, spring->damping_04, spring->limit_08, time);
    Approach(&value->z, &rate->z, target->z, spring->stiffness_00, spring->damping_04, spring->limit_08, time);
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void FlatDirection(Vec2 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static __inline__ void ScaleFlat(Vec3 *d, const Vec2 *v, float k)
{
    d->x = k * v->x;
    d->z = k * v->z;
    d->y = 0.0f;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void SubtractScaled(Vec3 *d, const Vec3 *v, float k)
{
    d->x -= v->x * k;
    d->y -= v->y * k;
    d->z -= v->z * k;
}

static __inline__ void Add(Vec3 *d, const Vec3 *v)
{
    d->x += v->x;
    d->y += v->y;
    d->z += v->z;
}

static __inline__ float SetLength(Vec2 *v, float wanted)
{
    float square = v->x * v->x + v->z * v->z;
    float length;

    if (square < 2.3841858e-07f)
        return 0.0f;
    length = sqrtf(square);
    square = wanted / length;
    v->x = square * v->x;
    v->z = square * v->z;
    return length;
}

static __inline__ void Chase(Obj *o, Walk *walk, Target *target, float time)
{
    Vec2 dir;
    Vec3 goal;

    if (target->type_40->key_24 == 0xC9B607EE)
        func_14DBD8(target, &goal);
    else
        Copy(&goal, &target->pos_30);
    FlatDirection(&dir, &goal, &o->pos_30);
    SetLength(&dir, 1.0f);
    ApproachSpeed(&walk->speed_08, &walk->speed_rate_0C, 5.0f, &D_001C6E20, walk->frame_time_50);
    ApproachDirection(&walk->dir_18, &walk->dir_rate_20, &dir, &D_001C6E30, walk->frame_time_50);
    o->pos_30.y -= time + time;
}

static __inline__ void Slide(Vec3 *pos, const Walk *walk, float time)
{
    Vec3 step;

    ScaleFlat(&step, &walk->dir_18, walk->speed_08 * time);
    SubtractScaled(&step, &walk->normal_28, Dot(&walk->normal_28, &step));
    Add(pos, &step);
}

void func_150628(Obj *o, float time)
{
    Walk *walk = o->walk_58;
    Target *target = walk->target_00;

    if (target != 0) {
        if (!(target->flags_64 & 1)) {
            func_150B48(o, o->state_45, 1);
            return;
        }
        Chase(o, walk, target, time);
    } else {
        ApproachSpeed(&walk->speed_08, &walk->speed_rate_0C, 0.0f, &D_001C6E20, walk->frame_time_50);
        if (o->state_45 == 1)
            o->pos_30.y -= time + time;
    }
    Slide(&o->pos_30, walk, time);
}
