/* RAC5 role
 * Symbol: func_10BFA0
 * Name: UpdateShotHover
 * Kind: inferred
 * Subsystem: Giant Clank / Shot states
 * Confidence: medium
 * Behavior: Per-frame step of one state of a shot. It turns the shot, moves
 *   it to its target point with a damped spring, and changes to state 1 when
 *   its range value is negative and it has come to rest, or to state 3 when
 *   its time is over and it has come to rest. Otherwise, when the wait time is
 *   over, it picks a random point around the anchor in the view plane as the
 *   new target, sets a new wait time of 12.5 to about 20.83 frames and turns the facing
 *   to that direction.
 * Evidence: The state change calls the leave and enter handlers of the table
 *   D_0016FF50 as in the shot spawner and the cannon ball step of this module.
 *   func_0EB788 and func_0EA938 move vectors into and out of the frame
 *   D_002F3D68, and func_10B2B8 and func_0E8A98 build the stored rotation from
 *   the new direction. The names of the states and of the shot class are not
 *   known.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x10D220
 */

/* LEVEL_15.REL:0x10D220 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Basis;

typedef struct Shot Shot;

typedef struct {
    char pad_00[8];
    void (*enter)(Shot *shot);
    void (*leave)(Shot *shot);
    char pad_10[0xC];
} State;

typedef struct {
    State *states;
    int count;
} StateSet;

struct Shot {
    int w00;
    int state;
    float time;
    float wait;
    float velocity[3];
    float target[3];
    char pad_28[0x8C];
    float rotation[4];
    float position[3];
    char pad_D0[0x12C];
    Vec3 anchor;
    float facing[4];
    float size;
    float range;
    char pad_220[0xC];
    float spin[4];
};

extern float D_002EF6D0;
extern float D_002EF6D4;
extern StateSet D_0016FF50;
extern Basis D_002F3D68;

extern float atan2f(float y, float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern void func_0E6200(float *v, float *out, float *n, float a0, float a1);
extern void func_0EB788(float *out, float *m, float *v, int flag);
extern void func_0EA938(Vec3 *out, Basis *basis, Vec3 *in);
extern void func_10B2B8(Basis *out, Vec3 *direction);
extern void func_0E8A98(void *dst, void *src);

static __inline__ void SetState(Shot *shot, int state)
{
    State *s = D_0016FF50.states + shot->state;

    if (s->leave != 0) {
        s->leave(shot);
    }
    shot->state = state;
    s = D_0016FF50.states + state;
    if (s->enter != 0) {
        s->enter(shot);
    }
}

static __inline__ void Spring(float *position, float *velocity, float goal, float damping, float step)
{
    float offset = *position - goal;
    float speed = (*velocity + offset * step) * damping;
    float next = speed + offset * damping;

    *velocity = speed - next * step;
    *position = next + goal;
}

static __inline__ void Spring3(float *position, float *velocity, const float *target, float damping, float step)
{
    int i;

    for (i = 0; i < 3; i++) {
        Spring(&position[i], &velocity[i], target[i], damping, step);
    }
}

static __inline__ float LengthSq(const float *v)
{
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandRange(float low, float high)
{
    float span = high - low;

    return low + span * Random();
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

static __inline__ float SinFromCos(float angle, float c)
{
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

static __inline__ void Set3(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void Add3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Normalize3(Vec3 *d, const Vec3 *v)
{
    float inverse = 1.0f / Sqrt(LengthSq(&v->x));

    d->x = inverse * v->x;
    d->y = inverse * v->y;
    d->z = inverse * v->z;
}

void func_10BFA0(Shot *shot)
{
    int moving;
    int hold;
    float time;
    float wait;

    func_0E6200(shot->rotation, shot->spin, shot->facing, (0.5f * STEP), D_002EF6D0);
    Spring3(shot->position, shot->velocity, shot->target, D_002EF6D4, 0.32f);
    moving = LengthSq(shot->velocity) > 0.0016f;
    hold = 1;
    if (shot->range < 0.0f) {
        if (moving) {
            hold = 0;
        } else {
            SetState(shot, 1);
            return;
        }
    }
    time = shot->time - 1.0f;
    if (time <= 0.0f) {
        hold = 0;
        if (!moving) {
            SetState(shot, 3);
            return;
        }
    }
    shot->time = time;
    wait = shot->wait - 1.0f;
    if (wait < 0.0f && hold) {
        Basis *view = &D_002F3D68;
        Vec3 offset;
        Vec3 local;
        Vec3 step;
        Vec3 world;
        Vec3 direction;
        Basis basis;
        float angle;
        float radius;
        float c;
        float s;

        Sub3(&offset, (Vec3 *)shot->position, &shot->anchor);
        func_0EB788(&local.x, &view->right.x, &offset.x, 0);
        angle = atan2f(local.y, local.x) + 3.1415927410125732f;
        angle -= 1.5707963705062866f;
        angle += Random() * 3.1415927410125732f;
        angle = WrapAngle(angle);
        radius = shot->size * (Random() + 3.0f);
        c = cosf(angle);
        s = SinFromCos(angle, c);
        Set3(&step, c * radius, s * radius, 0.0f);
        func_0EA938(&world, view, &step);
        Add3((Vec3 *)shot->target, &shot->anchor, &world);
        shot->wait = RandRange(12.5f, 20.833332f);
        Normalize3(&direction, &world);
        func_10B2B8(&basis, &direction);
        func_0E8A98(shot->facing, &basis);
    } else {
        shot->wait = wait;
    }
}
