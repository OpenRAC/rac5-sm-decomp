/* RAC5 role
 * Symbol: func_15EEF8
 * Name: FireLobbedShotAtTarget
 * Kind: descriptive
 * Subsystem: Enemy / Ranged attack
 * Confidence: medium
 * Behavior: Computes the horizontal distance and the height from the muzzle
 *   to the target. For a flat shot the flight time is 0.6 times the configured
 *   power and scale; for an arc it solves the quadratic with a gravity of
 *   -0.01088889 per frame squared, with the discriminant clamped at zero and a
 *   configured choice of root. It then builds the velocity as forward times
 *   the time plus up times the speed, passes it to func_037288 with 1.4 times
 *   the time, and changes the object's state.
 * Evidence: The constant equals 9.8 / 900, gravity at 30 frames per second,
 *   and the root expression is the standard quadratic formula. func_037288
 *   forwards its arguments to a virtual method of the held object. The words
 *   forward and up are inferred from how the two vectors are scaled.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x15EEF8; one complete USA placement
 */

/* LEVEL_02.REL:0x15EEF8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Target;

typedef struct {
    char pad_00[8];
    float scale;
    char pad_0C[0xA4];
    Vec3 muzzle;
    float power;
    char pad_C0[4];
    unsigned char arc;
    unsigned char high;
    char pad_C6[2];
    float speed;
} Config;

typedef struct {
    Target *target;
} Aim;

typedef struct {
    char pad_00[0x10];
    Vec3 up;
    char pad_1C[4];
    Vec3 forward;
    char pad_2C[0x28];
    Config *config;
    Aim *aim;
} Obj;

extern float sqrtf(float x);
extern void func_037288(Obj *o, Vec3 *velocity);
extern void func_15D640(Obj *o, int mode);
extern void func_15F968(Obj *o);

static __inline__ void Sub3(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale3(Vec3 *r, Vec3 *a, float k)
{
    r->x = k * a->x;
    r->y = k * a->y;
    r->z = k * a->z;
}

static __inline__ void AddScaled3(Vec3 *r, Vec3 *a, float k)
{
    r->x += a->x * k;
    r->y += a->y * k;
    r->z += a->z * k;
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = Dot(v, v);
    float length;
    float inverse;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = sqrtf(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

static __inline__ float *Max(float *a, float *b)
{
    return *b < *a ? a : b;
}

void func_15EEF8(Obj *o)
{
    Config *c = o->config;
    Target *target = o->aim->target;
    Vec3 velocity;
    Vec3 d;
    float height;
    float distance;
    float speed;
    float gravity;
    float square;
    float zero;
    float root;
    float time;

    Sub3(&d, &c->muzzle, &target->position);
    height = d.y;
    d.y = 0.0f;
    distance = Normalize(&d);
    speed = c->speed * c->power * c->scale;
    gravity = -0.010888890363276005f;
    if (c->arc == 0) {
        time = c->power * c->scale * 0.6f;
    } else {
        zero = 0.0f;
        square = speed * speed - 4.0f * (0.5f * gravity) * -height;
        square = *Max(&square, &zero);
        if (c->high)
            root = (-speed + sqrtf(square)) / gravity;
        else
            root = (-speed - sqrtf(square)) / gravity;
        time = distance / root;
    }
    Scale3(&velocity, &o->forward, time);
    AddScaled3(&velocity, &o->up, speed);
    ((void (*)(Obj *o, Vec3 *velocity, float time))func_037288)(o, &velocity, time * 1.4f);
    func_15D640(o, 2);
    func_15F968(o);
}
