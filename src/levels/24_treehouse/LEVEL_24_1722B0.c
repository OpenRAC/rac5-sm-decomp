/* RAC5 role
 * Symbol: func_1722B0
 * Name: MiniTurretBall_Update
 * Kind: inferred
 * Subsystem: Weapons / Mini turret
 * Confidence: high
 * Behavior: Per-frame update of the thrown turret ball. It normalizes the
 *   velocity and tests the path of this frame for a hit. Without a hit it
 *   rotates the ball around its stored axis, adds the acceleration to the
 *   velocity and moves the ball. With a hit it builds an upright matrix at the
 *   ball position from the flight direction, passes it with the stored turret
 *   to func_170A48 and removes the ball.
 * Evidence: Installed as the update callback of the class named
 *   MiniTurretBall. func_01ECB8 is the accepted path test, func_119FA0 and
 *   func_11B588 build and apply an axis rotation, and func_076D68 is the
 *   accepted removal call; D_001E8C08 is the up direction.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1722B0; one complete USA placement
 */

/* LEVEL_24.REL:0x1722B0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Mat4;

typedef struct {
    float m[9];
} Mat3;

typedef struct {
    int words[8];
} Contact;

typedef struct {
    void *turret;
    Vec3 acceleration;
    Vec3 axis;
    Vec3 velocity;
    float spin;
} State;

typedef struct {
    Mat4 frame;
    char pad_40[0x18];
    State *state;
} Ball;

extern Vec3 D_001E8C08;

extern float sqrtf(float x);
extern int func_01ECB8(float length, float *distance, Contact *contact, Vec3 *from, Vec3 *dir, int a, int b, int c);
extern void func_119FA0(Mat3 *m, Vec3 *axis, float angle);
extern void func_11B588(Mat4 *d, Mat4 *a, Mat3 *b);
extern void *func_170A48(void *turret, Mat4 *frame);
extern void func_076D68(Ball *o, int notify);

static __inline__ float Length(Vec3 *v)
{
    float sq = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(sq);
}

static __inline__ void Scale(Vec3 *d, float s, Vec3 *v)
{
    d->x = s * v->x;
    d->y = s * v->y;
    d->z = s * v->z;
}

static __inline__ void Accumulate(Vec3 *d, Vec3 *v)
{
    d->x += v->x;
    d->y += v->y;
    d->z += v->z;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Cross(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Normalize(Vec3 *d, Vec3 *v)
{
    float length = Length(v);
    float inverse = 1.0f / length;

    Scale(d, inverse, v);
    return length;
}

static __inline__ void SetW(Mat4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void MakeFrame(Mat4 *m, Vec3 *pos, Vec3 *dir)
{
    Copy((Vec3 *)&m->up, &D_001E8C08);
    Copy((Vec3 *)&m->pos, pos);
    Cross((Vec3 *)&m->right, (Vec3 *)&m->up, dir);
    Cross((Vec3 *)&m->forward, (Vec3 *)&m->right, (Vec3 *)&m->up);
    SetW(m);
}

typedef union {
    struct {
        Vec4 up;
        Mat4 frame;
    } place;
    Mat3 turn;
} Work;

void func_1722B0(Ball *o)
{
    State *state;
    Contact contact;
    Vec3 dir;
    float distance;
    float length;
    Work work;

    state = o->state;
    length = Normalize(&dir, &state->velocity);
    if (func_01ECB8(length, &distance, &contact, (Vec3 *)&o->frame.pos, &dir, 0x28, 0, 0)) {
        Normalize((Vec3 *)&work.place.up, &state->velocity);
        MakeFrame(&work.place.frame, (Vec3 *)&o->frame.pos, (Vec3 *)&work.place.up);
        func_170A48(state->turret, &work.place.frame);
        func_076D68(o, 1);
    } else {
        func_119FA0(&work.turn, &state->axis, state->spin);
        func_11B588(&o->frame, &o->frame, &work.turn);
        Accumulate(&state->velocity, &state->acceleration);
        Accumulate((Vec3 *)&o->frame.pos, &state->velocity);
    }
}
