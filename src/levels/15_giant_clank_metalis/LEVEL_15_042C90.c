/* RAC5 role
 * Symbol: func_042C90
 * Name: UpdatePathRide
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: Per-frame update of the hero while travelling along a path
 *   object. In state 1 it advances the path distance, springs the hero
 *   position and heading toward the next path point and sprays a cone of
 *   particles behind the hero. Near the end of the path it picks a goal ahead
 *   of the hero, switches to state 2, springs the hero to that goal and puts
 *   the hero back into the normal mode once the motion has settled. The final
 *   pose is copied to the body object.
 * Evidence: func_013448 returns the path point for D_00180E78.distance,
 *   which grows by the speed stored in the path data. The remaining path
 *   length below 6 or result 3 sets hero->rideState to 2 and calls
 *   func_044548. The settle test compares the three spring speeds with 0.01
 *   before func_0619E8 starts animation 0 on hero->body.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x042C90, LEVEL_21.REL + 0x042C90; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x042C90 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int pad00;
    Vec4 *points;
    int pad08;
    int pad0C;
    float length;
    unsigned short count;
} Path;

typedef struct {
    char pad00[0x14];
    Path *path;
    char pad18[0x10];
    float speed;
} RideData;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
    char pad40[6];
    unsigned char visible;
    char pad47[0x0D];
    RideData *data;
} Moby;

typedef struct {
    Vec3 goal;
    int pad0C;
    int segment;
    float offset;
    float position;
    float distance;
    Vec3 speed;
    Moby *moby;
} Ride;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
    char pad040[0xC2];
    unsigned short mode;
    char pad104[4];
    unsigned short rideState;
    char pad10A[0xF6];
    Vec4 direction;
    Vec4 wanted;
    Vec4 turn;
    char pad230[0xAC];
    float ground;
    float height;
    float fallSpeed;
    char pad2E8[0x84];
    int timer;
    char pad370[0x22C];
    Moby *body;
} Hero;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
    float cosine;
    float low;
    float high;
    void *sprite;
    Vec3 velocity;
} Cone;

extern float D_00143F04;
extern int D_00148C38;
extern void *D_0014943C;
extern Vec3 D_0016C608;
extern char D_00180E40[];
extern Ride D_00180E78;

extern float sqrtf(float x);
extern float fabsf(float x);

extern int func_013448(Vec3 *out, float distance, Path *path, float *position, int *segment, float *offset, int loop);
extern void func_042B80(Hero *hero);
extern void func_044548(Hero *hero);
extern void func_0619E8(Moby *moby, unsigned int animation, int a, int b, float blend, float start);
extern void func_080B38(int i, float x0, float x1, float y0, float y1, float z0, float z1);
extern void func_0CF860(void *pool, Cone *cone, int count, float phase, float step);
extern unsigned int func_13FF70(float value);

#define COPY4(out, v) ((out).x = (v).x, (out).y = (v).y, (out).z = (v).z, (out).w = (v).w)

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Square(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ const int *MinRef(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int Min(int a, int b)
{
    return *MinRef(&a, &b);
}

static __inline__ int Ticks(void)
{
    return Min((int)(D_00143F04 * 59.998802f), 2);
}

static __inline__ void Follow(float *position, float *velocity, float target, float stiffness, float damping, float limit)
{
    int steps = Ticks();
    int i;

    for (i = 0; i < steps; i++) {
        float next = (target - *position) * stiffness - *velocity * damping;

        *velocity = next;
        if (next > limit) {
            *velocity = limit;
        } else if (next < -limit) {
            *velocity = -limit;
        }
        *position += *velocity;
    }
}

static __inline__ const unsigned int *MinCountRef(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int MinCount(unsigned int a, unsigned int b)
{
    return *MinCountRef(&a, &b);
}

static __inline__ unsigned int Count(void)
{
    return MinCount(func_13FF70(D_00143F04 * 59.998802f), 2);
}

static __inline__ void Turn(float *value, float target, float *speed, float stiffness, float damping, float limit)
{
    unsigned int steps = Count();
    unsigned int i;

    for (i = 0; i < steps; i++) {
        float next = *speed + ((target - *value) * stiffness - *speed * damping);

        *speed = next;
        if (next > limit) {
            *speed = limit;
        } else if (next < -limit) {
            *speed = -limit;
        }
        *value += *speed;
    }
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = Square(v);

    if (!(square < 2.3841858e-07f)) {
        float k = 1.0f / Sqrt(square);

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static __inline__ void SetNormalized(Vec3 *out, const Vec3 *v)
{
    float length = Square(v);
    float k;

    if (length < 2.3841858e-07f)
        return;
    length = Sqrt(length);
    k = 1.0f / length;
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetCopy(Vec3 *out, const Vec3 *v)
{
    Set(out, v->x, v->y, v->z);
}

static __inline__ void SetNormalizedOr(Vec3 *out, const Vec3 *v, const Vec3 *other)
{
    float square = Square(v);

    if (square < 2.3841858e-07f) {
        Copy(out, other);
    } else {
        float k = 1.0f / Sqrt(square);

        out->x = k * v->x;
        out->y = k * v->y;
        out->z = k * v->z;
    }
}

static __inline__ void SetDifference(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    Set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static __inline__ void SetCross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    Set(out, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Combine(Vec3 *out, const Vec3 *a, float ka, const Vec3 *b, float kb)
{
    float ax = a->x * ka;
    float ay = a->y * ka;
    float az = a->z * ka;
    float bx = b->x * kb;
    float by = b->y * kb;
    float bz = b->z * kb;

    Set(out, ax + bx, ay + by, az + bz);
}

static __inline__ void TurnHero(Hero *hero)
{
    Vec4 right;
    Vec4 up;

    Turn(&hero->direction.x, hero->wanted.x, &hero->turn.x, 0.1f, 0.2f, 0.4f);
    Turn(&hero->direction.y, hero->wanted.y, &hero->turn.y, 0.1f, 0.2f, 0.4f);
    Turn(&hero->direction.z, hero->wanted.z, &hero->turn.z, 0.1f, 0.2f, 0.4f);
    hero->direction.w = 0.0f;
    Normalize((Vec3 *)&hero->direction);
    Cross((Vec3 *)&right, &D_0016C608, (Vec3 *)&hero->direction);
    {
        float square = right.x * right.x + right.y * right.y + right.z * right.z;

        if (!(square < 2.3841858e-07f)) {
            float k = 1.0f / Sqrt(square);

            right.x *= k;
            right.y *= k;
            right.z *= k;
        }
    }
    right.w = 0.0f;
    Cross((Vec3 *)&up, (Vec3 *)&hero->direction, (Vec3 *)&right);
    up.w = 0.0f;
    Copy4(&hero->front, &hero->direction);
    Copy4(&hero->right, &right);
    Copy4(&hero->up, &up);
}

static __inline__ void RideAlong(Hero *hero, RideData *data, Path *path, Vec4 *points)
{
    Vec3 before;
    Vec3 point;
    Vec3 delta;
    int result;
    float remaining;

    func_042B80(hero);
    Copy(&before, (Vec3 *)&hero->position);
    D_00180E78.distance += data->speed;
    result = func_013448(&point, D_00180E78.distance, path, &D_00180E78.position, &D_00180E78.segment, &D_00180E78.offset, 0);
    remaining = path->length - D_00180E78.position;
    if (result == 3 || remaining < 6.0f) {
        hero->rideState = 2;
        hero->wanted.y = 0.0f;
        Scale(&delta, (Vec3 *)&hero->direction, 6.0f);
        Add(&D_00180E78.goal, (Vec3 *)&hero->position, &delta);
        D_00180E78.goal.y = points[path->count - 1].y;
        func_044548(hero);
    } else {
        int segment;

        Follow(&hero->position.x, &D_00180E78.speed.x, point.x, 0.1f, 0.2f, 0.4f);
        Follow(&hero->position.y, &D_00180E78.speed.y, point.y, 0.1f, 0.2f, 0.4f);
        Follow(&hero->position.z, &D_00180E78.speed.z, point.z, 0.1f, 0.2f, 0.4f);
        segment = D_00180E78.segment;
        if (result == 1) {
            Sub(&delta, (Vec3 *)&points[segment - 1], (Vec3 *)&points[segment]);
            SetNormalized((Vec3 *)&hero->wanted, &delta);
        } else {
            Sub(&delta, (Vec3 *)&points[segment + 1], (Vec3 *)&points[segment]);
            SetNormalized((Vec3 *)&hero->wanted, &delta);
        }
        TurnHero(hero);
    }
    if (D_00180E78.moby->visible == 1) {
        Cone cone;
        Vec3 side;

        SetDifference(&cone.velocity, (Vec3 *)&hero->position, &before);
        SetNormalizedOr(&delta, &cone.velocity, (Vec3 *)&hero->front);
        Set(&delta, -delta.x, -delta.y, -delta.z);
        SetCopy(&cone.position, (Vec3 *)&hero->position);
        SetCross(&cone.right, &D_0016C608, &delta);
        {
            float k = 1.0f / Sqrt(cone.right.x * cone.right.x + cone.right.y * cone.right.y + cone.right.z * cone.right.z);

            cone.right.x = k * cone.right.x;
            cone.right.y = k * cone.right.y;
            cone.right.z = k * cone.right.z;
        }
        SetCross(&side, &delta, &cone.right);
        Combine(&cone.forward, &delta, 0.8660254f, &side, 0.5f);
        Combine(&cone.up, &side, 0.8660254f, &delta, -0.5f);
        cone.high = 0.5f;
        cone.cosine = 0.8660254f;
        cone.low = 0.0f;
        cone.sprite = D_00180E40;
        func_0CF860(D_0014943C, &cone, 10, 0.0f, 0.0f);
        if (D_00148C38 & 8)
            func_080B38(0, 2.0f, 8.5f, 9.0f, 15.0f, 0.2f, 0.3f);
    }
}

void func_042C90(Hero *hero)
{
    RideData *data = D_00180E78.moby->data;
    Path *path = data->path;
    Vec4 *points = path->points;
    Moby *body;

    if (hero->rideState == 1)
        RideAlong(hero, data, path, points);
    if (hero->rideState == 2) {
        Follow(&hero->position.x, &D_00180E78.speed.x, D_00180E78.goal.x, 0.05f, 0.2f, 0.4f);
        Follow(&hero->position.y, &D_00180E78.speed.y, D_00180E78.goal.y, 0.05f, 0.2f, 0.4f);
        Follow(&hero->position.z, &D_00180E78.speed.z, D_00180E78.goal.z, 0.05f, 0.2f, 0.4f);
        TurnHero(hero);
        if (fabsf(D_00180E78.speed.x) < 0.01f && fabsf(D_00180E78.speed.y) < 0.01f && fabsf(D_00180E78.speed.z) < 0.01f) {
            float speed = 0.0f;

            hero->mode = 0;
            hero->timer = 0;
            func_0619E8(hero->body, 0, 0, 1, 0.4f, speed);
            hero->fallSpeed = speed;
            hero->height = hero->ground = hero->position.y;
        }
    }
    body = hero->body;
    COPY4(body->front, hero->front);
    COPY4(body->right, hero->right);
    COPY4(body->up, hero->up);
    COPY4(body->position, hero->position);
}
