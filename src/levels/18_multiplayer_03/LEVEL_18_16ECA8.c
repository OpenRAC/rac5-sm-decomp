/* RAC5 role
 * Symbol: func_16ECA8
 * Name: Polarizer_MoveHeldObject
 * Kind: descriptive
 * Subsystem: Gadgets / Polarizer
 * Confidence: high
 * Behavior: Asks func_16F1D8 for the aim point. In mode 1 a damped spring
 *   speeds the pull up, the held object moves that far towards the point, and
 *   mode 2 starts once the point is within one step. In mode 2 the object is
 *   set on the point and can turn slowly about an axis. In both modes the
 *   handler of the object is called before and after the move with events 3
 *   and 4, and a sphere test with func_01CF08 pushes the object out of walls.
 *   In mode 2 a wall hit can also move the holder back by the push without its
 *   upward part.
 * Evidence: The only caller is the update slot of the class Polarizer.
 *   func_16F428 finds the handler by the kind of the held object. The spring
 *   runs at most two steps per frame, from the frame time D_0019C1A4 times 60.
 *   That the record at the start of the state is the holding hero follows from
 *   the push vector added to it at a high offset; this was not checked
 *   further.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x16ECA8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x16ECA8 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Mat3 {
    Vec4 right;
    Vec4 up;
    Vec4 at;
} Mat3;

typedef struct Actor {
    Vec4 right;
    Vec4 up;
    Vec4 at;
    Vec4 pos;
} Actor;

typedef struct Owner {
    char pad000[0xAA4];
    Vec4 push;
} Owner;

typedef struct State {
    Owner *owner;
    int pad04[2];
    Actor *actor;
    char pad10[0x30];
    float speed;
    float topSpeed;
    float accel;
    float stiffness;
    float damping;
    float maxAccel;
    char pad58[0x12C];
    unsigned char mode;
} State;

typedef struct Obj {
    char pad00[0x58];
    State *state;
} Obj;

typedef struct Carry {
    float height;
    float radius;
    char pad08[0x10];
    float turn;
    unsigned char push;
} Carry;

typedef struct Handler {
    void (*onCarry)(Actor *actor, Obj *obj, int event);
} Handler;

extern float D_0019C1A4;

extern float sqrtf(float x);
extern void func_16F1D8(Obj *obj, Vec4 *goal, Carry *carry);
extern Handler *func_16F428(Actor *actor);
extern int func_01CF08(Vec4 *out, Vec4 *normal, Vec4 *center, int mask, int value, float radius);
extern void func_102188(Mat3 *m, Actor *axis, float angle);
extern void func_1029C0(Actor *out, Actor *a, Mat3 *m);

static __inline__ void Copy(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Add(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Sub(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale(Vec4 *d, Vec4 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static __inline__ float Dot(Vec4 *a, Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(Vec4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Project(Vec4 *out, Vec4 *v, Vec4 *axis)
{
    Vec4 along;
    float k;

    k = Dot(v, axis);
    along.x = k * axis->x;
    along.y = k * axis->y;
    along.z = k * axis->z;
    Sub(out, v, &along);
}

static __inline__ void Normalize(Vec4 *v)
{
    float len2;
    float inv;

    len2 = Dot(v, v);
    if (len2 < 2.3841858e-07f)
        return;
    inv = 1.0f / Sqrt(len2);
    Scale(v, v, inv);
}

static __inline__ int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int MinValue(int a, int b)
{
    return *Min(&a, &b);
}

static __inline__ void Spring(float *pos, float target, float *vel, float k, float damp, float limit, int steps)
{
    float v;
    int i;

    for (i = 0; i < steps; i++) {
        v = (target - *pos) * k - *vel * damp;
        *vel = v;
        if (v > limit)
            *vel = limit;
        else if (v < -limit)
            *vel = -limit;
        *pos = *pos + *vel;
    }
}

void func_16ECA8(Obj *obj, Carry *carry)
{
    State *st;
    Actor *a;
    Handler *h;
    Handler *rideHandler;
    Vec4 goal;
    union {
        struct {
            Vec4 step;
            Vec4 center;
            Vec4 hit;
            Vec4 normal;
        } go;
        Mat3 spin;
        struct {
            Vec4 center;
            Vec4 hit;
        } ride;
    } u;
    Vec4 normal;
    Vec4 move;
    Vec4 side;
    float len;
    float k;

    st = obj->state;
    a = st->actor;
    if (st->mode == 1) {
        func_16F1D8(obj, &goal, carry);
        Spring(&st->speed, st->topSpeed, &st->accel, st->stiffness, st->damping, st->maxAccel, MinValue((int)(D_0019C1A4 * 59.9988022f), 2));
        Sub(&u.go.step, &goal, &a->pos);
        len = Length(&u.go.step);
        if (len <= st->speed) {
            st->mode = 2;
            return;
        }
        k = st->speed / len;
        Scale(&u.go.step, &u.go.step, k);
        Add(&a->pos, &a->pos, &u.go.step);
        h = func_16F428(a);
        h->onCarry(st->actor, obj, 3);
        Copy(&u.go.center, &a->pos);
        u.go.center.y = u.go.center.y + carry->height;
        if (func_01CF08(&u.go.hit, &u.go.normal, &u.go.center, 0x28, 0, carry->radius) != 0) {
            u.go.hit.y = u.go.hit.y - carry->height;
            Copy(&a->pos, &u.go.hit);
        }
        h->onCarry(st->actor, obj, 4);
    } else if (st->mode == 2) {
        func_16F1D8(obj, &goal, carry);
        if (carry->turn != 0.0f) {
            func_102188(&u.spin, a, 0.1f);
            func_1029C0(a, a, &u.spin);
            Normalize(&a->right);
        }
        Copy(&a->pos, &goal);
        rideHandler = func_16F428(a);
        rideHandler->onCarry(st->actor, obj, 3);
        Copy(&u.ride.center, &a->pos);
        u.ride.center.y = u.ride.center.y + carry->height;
        if (func_01CF08(&u.ride.hit, &normal, &u.ride.center, 0x28, 0, carry->radius) != 0) {
            u.ride.hit.y = u.ride.hit.y - carry->height;
            Copy(&a->pos, &u.ride.hit);
            if (carry->push) {
                Sub(&move, &u.ride.hit, &u.ride.center);
                Project(&side, &move, &a->up);
                Add(&st->owner->push, &st->owner->push, &side);
            }
        }
        rideHandler->onCarry(st->actor, obj, 4);
    }
}
