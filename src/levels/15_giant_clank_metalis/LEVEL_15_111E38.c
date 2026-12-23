/* RAC5 role
 * Symbol: func_111E38
 * Name: StartBeamParticleFlight
 * Kind: descriptive
 * Subsystem: Effects / Beam particles
 * Confidence: medium
 * Behavior: Prepares a particle to fly from its start point to its goal. It
 *   first moves the goal back by half the velocity, takes the direction to it
 *   (or a fixed forward vector when both points coincide) and plans the flight
 *   time from distance, speed and acceleration. It stores the reciprocal times
 *   and easing values, builds a basis along the direction, picks a random axis
 *   around it and stores the roll angle needed to reach the configured turn.
 *   It then resets the particle's orientation and position, starts its
 *   animation and sets one value to 1.
 * Evidence: func_0E5AD8 splits a distance into ramp and cruise phases,
 *   func_0EB9C8 builds two perpendicular vectors, func_0ED2D0 rotates a vector
 *   around an axis, and func_0FCE60 resets the animation record with a
 *   callback. The meaning of the value at 0x2CC is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x111E38, LEVEL_21.REL + 0x111E38; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x111E38 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 side;
    Vec3 up;
    Vec3 forward;
} Basis;

typedef struct {
    char pad_000[0xC];
    float speed_00C;
    float acceleration_010;
    float turn_014;
    char pad_018[0x114 - 0x18];
    char preset_114[4];
} Config;

typedef struct {
    int *w_00;
    int state_04;
    float time_08;
    float rate_0C;
    float ease_10;
    float ease_in_14;
    float ease_out_18;
    Vec3 delta_1C;
    Basis basis_28;
    unsigned char b_4C;
    float ramp_50;
    float cruise_54;
    Vec3 axis_58;
    float angle_64;
    int w_68;
    Vec3 velocity_6C;
    int w_78;
    Basis orientation_7C;
    Vec3 position_A0;
    char pad_AC[0x110 - 0xAC];
    char anim_110[0x110];
    Vec3 start_220;
    Vec3 goal_22C;
    char pad_238[0x254 - 0x238];
    Config *config_254;
    char pad_258[0x2CC - 0x258];
    float alpha_2CC;
} Particle;

extern Basis D_002F3D68;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern void func_0E5AD8(float *ramp, float *time, float *ease, float distance, float speed, float acceleration);
extern void func_0EB9C8(Vec3 *side, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern void func_0ED2D0(Vec3 *out, Vec3 *v, Vec3 *axis, float s, float c);
extern void func_0E96C8(Basis *out, Basis *in);
extern char *func_0FCE60(char *anim, void (*callback)(void *out, void *entry, float scale));
extern void func_0FD520(char *entry, char *preset);
extern void func_0FD598(void *out, void *entry, float scale);

static __inline__ void AddScaled(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void BuildBasis(Basis *out, Vec3 *forward, Basis *world)
{
    func_0EB9C8(&out->side, &out->up, forward, &world->up, &world->side);
    Copy3(&out->forward, forward);
}

static __inline__ float Sign(float x)
{
    float sign;

    sign = 1.0f;
    if (x < 0.0f) {
        sign = -1.0f;
    }
    return sign;
}

static __inline__ void NormalizeOr(Vec3 *d, Vec3 *v, Vec3 *fallback)
{
    float len;
    float inv;

    len = Dot(v, v);
    if (len < 2.384185791015625e-07f) {
        Copy3(d, fallback);
    } else {
        inv = 1.0f / sqrtf(len);
        d->x = inv * v->x;
        d->y = inv * v->y;
        d->z = inv * v->z;
    }
}

static __inline__ float RandRange(float lo, float hi)
{
    float span;

    span = hi - lo;
    return lo + span * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ float Sine(float c, float angle)
{
    float s2;
    float s;

    s2 = 1.0f - c * c;
    s = sqrtf(s2);
    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

void func_111E38(Particle *o)
{
    Vec3 delta;
    Vec3 direction;
    Basis basis;
    Vec3 axis;
    float ramp;
    float time;
    float ease;
    Config *config;
    Basis *world;
    float speed;
    float acceleration;
    float distance;
    float rate;
    float fraction;
    float offset;
    float cruise;
    float angle;
    float c;
    float s;
    float roll;

    config = o->config_254;
    world = &D_002F3D68;
    AddScaled(&o->goal_22C, &o->goal_22C, &o->velocity_6C, -0.5f);
    Sub(&delta, &o->goal_22C, &o->start_220);
    NormalizeOr(&direction, &delta, &world->forward);
    speed = config->speed_00C;
    acceleration = config->acceleration_010;
    distance = Length(&delta);
    func_0E5AD8(&ramp, &time, &ease, distance, speed, acceleration);
    rate = 1.0f / time;
    fraction = ramp * rate;
    cruise = 1.0f / (1.0f - fraction);
    offset = -fraction * cruise;
    BuildBasis(&basis, &direction, world);
    angle = RandRange(-3.1415927410125732f, 3.1415927410125732f);
    c = cosf(angle);
    s = Sine(c, angle);
    func_0ED2D0(&axis, &basis.up, &basis.forward, s, c);
    roll = -atan2f(2.0f * c * Dot(&basis.side, &axis), 2.0f * c * c - 1.0f);
    o->time_08 = 0.0f;
    o->rate_0C = rate;
    o->ease_10 = ease;
    o->ease_in_14 = 1.0f / ease;
    o->ease_out_18 = 1.0f / (2.0f - ease);
    o->delta_1C = delta;
    o->basis_28 = basis;
    o->ramp_50 = offset;
    o->cruise_54 = cruise;
    o->b_4C = 0;
    o->axis_58 = axis;
    o->angle_64 = roll + config->turn_014 * Sign(roll);
    func_0E96C8(&o->orientation_7C, &basis);
    Copy3(&o->position_A0, &o->start_220);
    func_0FD520(func_0FCE60(o->anim_110, func_0FD598), config->preset_114);
    o->alpha_2CC = 1.0f;
}
