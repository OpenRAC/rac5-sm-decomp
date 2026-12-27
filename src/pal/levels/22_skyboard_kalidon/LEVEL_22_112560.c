/* RAC5 role
 * Symbol: func_112560
 * Name: UpdateFloatingObject
 * Kind: descriptive
 * Subsystem: Animation / Floating object
 * Confidence: high
 * Behavior: Runs only while the game state exists, the object has flag 0x200
 *   and its work record is active. Once a second it picks a new target 0.7
 *   units from the anchor in a random direction. Every call it moves the
 *   object toward the target with a damped spring that never overshoots, then
 *   turns the object by three degrees around its own axis without changing its
 *   position.
 * Evidence: func_0FE030 transforms a vector by a matrix, func_0FCF78 builds
 *   a rotation from an axis and an angle, and the position is replaced by
 *   D_001752D8 while func_0FD6F8 multiplies the matrices. The axis is itself
 *   transformed by the matrix at 0xF0 each call; the reason is unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x1137B8
 */

/* LEVEL_22.REL:0x1137B8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad_00[0xF0];
    Matrix frame;
    Vec3 anchor;
    Vec3 target;
    char pad_148[0xC];
    Vec3 axis;
    char pad_160[0x9C];
    unsigned char active;
    char pad_1FD[3];
    float speed;
} Work;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x1C];
    Work *work;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
} Actor;

typedef struct {
    int data[4];
} Game;

extern Game D_00186D40;
extern Vec3 D_001752D8;

extern int rand(void);
extern float fmodf(float x, float y);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_0FCF78(Matrix *out, const Vec3 *axis, float angle);
extern void func_0FD6F8(void *out, const void *a, const Matrix *b);
extern void func_0FE030(Vec3 *out, const Matrix *matrix, const Vec3 *in);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ Game *GetGame(void)
{
    return &D_00186D40;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    out->z = (float)rand() * 9.3132257e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radius = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

static __inline__ void Follow(Vec3 *position, const Vec3 *target, float *speed, float stiffness, float damping)
{
    float x = target->x;
    float y = target->y;
    float z = target->z;
    float dx = position->x - x;
    float dy = position->y - y;
    float dz = position->z - z;
    float distance = Sqrt(dx * dx + dy * dy + dz * dz);
    float rate = (*speed + distance * stiffness) * damping;
    float next = rate + distance * damping;
    float k;

    *speed = rate - next * stiffness;
    if (next <= 0.0f) {
        *speed = 0.0f;
        position->x = x;
        position->y = y;
        position->z = z;
    } else {
        k = next / distance;
        position->x = x + dx * k;
        position->y = y + dy * k;
        position->z = z + dz * k;
    }
}

void func_112560(Actor *actor)
{
    Work *work = actor->work;
    Game *game = GetGame();
    Matrix turn;
    Vec3 position;

    if (work == 0 || game == 0 || !(actor->flags & 0x200) || !work->active)
        return;
    if (actor->timer >= 1.0f) {
        actor->timer = fmodf(actor->timer, 1.0f);
        RandomDirection(&work->target);
        AddScaled(&work->target, &work->anchor, &work->target, 0.7f);
        work->speed = 0.0f;
    }
    Follow(&actor->position, &work->target, &work->speed, 0.01f, 0.95f);
    if (work->active) {
        func_0FE030(&work->axis, &work->frame, &work->axis);
        func_0FCF78(&turn, &work->axis, (0.052359883f * STEP));
        Copy(&position, &actor->position);
        Copy(&actor->position, &D_001752D8);
        func_0FD6F8(actor, actor, &turn);
        Copy(&actor->position, &position);
    }
}
