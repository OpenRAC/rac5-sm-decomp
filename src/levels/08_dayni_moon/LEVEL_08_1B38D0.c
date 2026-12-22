/* RAC5 role
 * Symbol: func_1B38D0
 * Name: CircleTowardPlayer
 * Kind: inferred
 * Subsystem: Boss / Movement
 * Confidence: medium
 * Behavior: Turns an actor on a circle around the point D_0026F558: the
 *   bearing of the player from that point gives a turn speed of one degree per
 *   step to the left or right, or none within ten degrees, which a damped
 *   spring follows. A second spring pulls the radius to 13. The position is
 *   set from angle and radius, the collision proxy is filed again, and the
 *   result is 1 when func_013770 returns at least 0.99.
 * Evidence: D_002843D0 is the player matrix and atan2f gives the bearing;
 *   D_0026F830 and D_0026F840 hold stiffness, damping and limit; func_089D30
 *   and func_09D490 are the box query and the proxy insert. That the result of
 *   func_013770 measures the facing is inferred from the limit.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B38D0; one complete USA placement
 */

/* LEVEL_08.REL:0x1B38D0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Actor Actor;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char grid;
    Actor *owner;
    struct Proxy **link;
} Proxy;

typedef struct {
    Proxy proxy;
    char pad018[0x38C];
    float side;
    float lean;
    float radius;
    float angle;
    char pad3B4[4];
    float drift;
    float spin;
    float turn;
} State;

struct Actor {
    Matrix matrix;
    char pad40[0x18];
    State *state;
};

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringTuning;

typedef struct {
    char pad00[0x68];
} Grid;

typedef struct {
    float step;
} Clock;

extern Clock D_00237E1C;
extern Vec3 D_0026F558;
extern float D_0026F778[];
extern SpringTuning D_0026F830;
extern SpringTuning D_0026F840;
extern Grid D_0027E978[];
extern Matrix D_002843D0;

extern float atan2f(float y, float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern float func_013770(Actor *actor, float *a, float *b, float *tuning);
extern int func_089D30(Vec4 *low, Vec4 *high, Actor *actor);
extern void func_09D490(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static inline float WrapAngle(float angle)
{
    if (angle > 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    else if (angle < -3.1415927410125732f)
        angle += 6.2831854820251465f;
    return angle;
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_00237E1C.step * 59.998802185058594f);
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

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void MoveRadius(Actor *actor)
{
    State *state = actor->state;

    Spring(&state->radius, &state->drift, 13.0f, D_0026F840.stiffness, D_0026F840.damping, D_0026F840.limit);
}

static inline void PlaceOnCircle(Actor *actor)
{
    State *state = actor->state;
    float angle = state->angle;
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    actor->matrix.position.x = D_0026F558.x + state->radius * c;
    actor->matrix.position.z = D_0026F558.z + state->radius * s;
}

static inline void Unlink(Proxy *p)
{
    if (p->link != 0) {
        *p->link = p->next;
        if (p->next != 0)
            p->next->link = p->link;
        p->link = 0;
    }
}

static inline int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void Link(Proxy *p, Vec4 *low, Vec4 *high, int grid, unsigned int flags)
{
    Unlink(p);
    p->grid = grid;
    func_09D490(&D_0027E978[grid], p, low, high, flags);
}

static inline void UpdateProxy(Proxy *p, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_089D30(&low, &high, p->owner))
        Link(p, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(p);
}

static inline int IsFacing(Actor *actor, float limit)
{
    return func_013770(actor, &actor->state->side, &actor->state->lean, D_0026F778) >= limit;
}

int func_1B38D0(Actor *actor)
{
    State *state = actor->state;
    Vec2 delta;
    float error;
    float target;

    delta.x = D_002843D0.position.x - D_0026F558.x;
    delta.y = D_002843D0.position.z - D_0026F558.z;
    error = WrapAngle(atan2f(delta.y, delta.x) - state->angle);
    target = 0.0f;
    if (error > 0.1745329350233078f)
        target = 0.01745329424738884f;
    else if (error < -0.1745329350233078f)
        target = -0.01745329424738884f;
    Spring(&state->turn, &state->spin, target, D_0026F830.stiffness, D_0026F830.damping, D_0026F830.limit);
    state->angle = WrapAngle(state->angle + state->turn);
    MoveRadius(actor);
    PlaceOnCircle(actor);
    UpdateProxy(&state->proxy, 0x1191);
    return IsFacing(actor, 0.99f);
}
