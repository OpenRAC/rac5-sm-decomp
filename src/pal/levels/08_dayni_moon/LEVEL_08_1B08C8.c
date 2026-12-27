/* RAC5 role
 * Symbol: func_1B08C8
 * Name: UpdateVehicleOnPlatform
 * Kind: inferred
 * Subsystem: Objects / Moving platform
 * Confidence: medium
 * Behavior: Per-frame step of an actor that travels with a moving platform.
 *   It plays a sound group, installs a callback and reads the platform
 *   position. In mode 6 a damped spring pulls its height towards the platform
 *   while it moves forward by about 1.08; when its animation ends it returns to mode
 *   1 and computes how fast to slide and slow down. In other modes it keeps
 *   the spring, moves forward with a decreasing speed until it reaches the
 *   platform, and starts the next phase when both motions have ended. It then
 *   sets the camera target and runs a proximity probe when its timer expires.
 * Evidence: func_16F600 returns the platform position and func_16F638 moves
 *   the platform on, func_1B36E8 passes the point to camera calls and
 *   func_1B0D50 probes nearby objects. The spring constants come from
 *   D_0026F7E0 and the offset from D_0026F7F8. What the actor is called and
 *   what D_002853B8 is used for are not known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1B1D68
 */

/* LEVEL_08.REL:0x1B1D68 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Rec Rec;

typedef struct {
    unsigned char pad00[0x1A4];
    float slide;
    float slideStep;
    unsigned char pad1AC[0x208];
    float springSpeed;
    unsigned char pad3B8[4];
    float deceleration;
    float speed;
    unsigned char pad3C4[4];
    unsigned char mode;
} State;

typedef struct {
    unsigned char pad00[0x30];
    Vec3 pos;
    unsigned char pad3C[9];
    unsigned char kind;
    unsigned char pad46[0xE];
    Rec **platform;
    State *state;
    unsigned char pad5C[0x14];
    float probeTimer;
} Obj;

typedef struct {
    unsigned char pad00[8];
    unsigned char volume;
} Sound;

extern void (*D_002853B8)(void);
extern float D_00237E1C;
extern const Vec3 D_0026F7F8;
extern const float D_0026F7E0[3];
extern const float D_00268ED0;

extern float fabsf(float x);
extern void func_1B3438(void);
extern char *func_08FEC8(int mask);
extern void func_0900B8(int a, int b, int c);
extern void func_16F600(Rec *platform, Vec3 *out);
extern void func_16F638(Rec *platform);
extern int func_084A40(Obj *o, int a);
extern void func_084C98(Obj *o, unsigned int index, float blend, int a, int b, float start);
extern void func_2028F0(void);
extern void func_202910(void);
extern void func_1B22A0(Obj *o, int kind, int a);
extern void func_1B36E8(Vec3 *pos);
extern void func_1B0D50(Obj *o);

static __inline__ int *MinRef(int *x, int *y)
{
    return *x < *y ? x : y;
}

static __inline__ int MinInt(int a, int b)
{
    return *MinRef(&a, &b);
}

static __inline__ void Spring(float *pos, float goal, float *speed, const float *tuning)
{
    float stiffness = tuning[0];
    float damping = tuning[1];
    float limit = tuning[2];
    int count = MinInt((int)(D_00237E1C * 59.998802185058594f), 2);
    int i;

    for (i = 0; i < count; i++) {
        float v = (goal - *pos) * stiffness - *speed * damping;

        *speed = v;
        if (v > limit)
            *speed = limit;
        else if (v < -limit)
            *speed = -limit;
        *pos += *speed;
    }
}

static __inline__ void Add(Vec3 *d, Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ int IsZero(float v)
{
    return fabsf(v) <= 9.999999747378752e-06f;
}

void func_1B08C8(Obj *o)
{
    State *st = o->state;
    Rec **link = o->platform;
    Vec3 at;
    Vec3 goal;
    Rec *platform;

    func_0900B8(2, ((Sound *)func_08FEC8(2))->volume, 255);
    D_002853B8 = func_1B3438;
    platform = *link;
    func_16F600(platform, &at);
    if (st->mode == 6) {
        Spring(&o->pos.y, D_0026F7F8.y + at.y, &st->springSpeed, D_0026F7E0);
        o->pos.z += (0.9000000357627869f * STEP);
        at.z += 27.0f;
        if (func_084A40(o, 0)) {
            float d;
            float distance;

            st->mode = 1;
            func_084C98(o, 1, 0.15000000596046448f, 0, 1, 0.0f);
            func_16F638(platform);
            func_16F600(platform, &goal);
            st->slide = at.z - goal.z;
            st->slideStep = -st->slide / 25.0f;
            d = (0.9000000357627869f * STEP) - D_00268ED0;
            distance = goal.z + D_0026F7F8.z - o->pos.z;
            st->speed = (0.9000000357627869f * STEP);
            st->deceleration = -(d * d) / (distance * 2.0f);
        }
    } else {
        int moving;
        unsigned char zero;

        Add(&goal, &at, &D_0026F7F8);
        Spring(&o->pos.y, goal.y, &st->springSpeed, D_0026F7E0);
        moving = D_00268ED0 < st->speed;
        if (moving) {
            o->pos.z += st->speed;
            st->speed += st->deceleration;
        } else {
            o->pos.z = goal.z;
        }
        zero = IsZero(st->slide);
        if (!zero) {
            st->slide += st->slideStep;
            if ((0.0f < st->slideStep && 0.0f < st->slide) || (st->slideStep < 0.0f && st->slide < 0.0f))
                st->slide = 0.0f;
            at.z += st->slide;
        } else if (!moving) {
            func_2028F0();
            func_202910();
            func_1B22A0(o, o->kind, 4);
        }
    }
    func_1B36E8(&at);
    o->probeTimer -= 1.0f;
    if (o->probeTimer <= 0.0f)
        func_1B0D50(o);
}
