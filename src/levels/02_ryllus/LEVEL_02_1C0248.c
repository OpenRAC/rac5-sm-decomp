/* RAC5 role
 * Symbol: func_1C0248
 * Name: FireRazorbackVolley
 * Kind: descriptive
 * Subsystem: Level 02 / Razorback
 * Confidence: high
 * Behavior: Fires four projectiles from joints of the Razorback. The common
 *   direction points at the hero on the ground plane but is limited to a small
 *   cone around the forward axis of the actor. When the hero holds the
 *   matching gadget and is in state 22, the direction is instead aimed 30
 *   degrees ahead on the circle around the object the hero is attached to.
 * Evidence: The strike handler of the Razorback calls it in mode 15.
 *   func_01ACB0 returns the position of the hero, func_083968 reads a joint
 *   position for the numbers in D_0023E6A8 and func_1C13C8 creates the
 *   attached object from a matrix. What state 22 and the attached object are
 *   is inferred from the fields read.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1C0248; one complete USA placement
 */

/* LEVEL_02.REL:0x1C0248 */
typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    Matrix transform;
    char pad40[5];
    unsigned char mode;
    unsigned char mode_step;
} Actor;

typedef struct {
    Matrix transform;
    char pad040[0x32C];
    int state;
    char pad370[0x1D0];
    Actor *held;
    char pad544[0x58];
    int gadget;
} Player;

extern Vec4 D_0022CE08;
extern int D_0023E6A8[];
extern Player D_0024C650;

extern float sqrtf(float x);
extern float sinf(float x);
extern float cosf(float x);
extern float atan2f(float y, float x);
extern Vec4 *func_01ACB0(void);
extern int func_01ACE0(void);
extern void func_083968(Actor *actor, Vec4 *out, int joint);
extern void func_1C13C8(Matrix *matrix, Actor *owner, Actor *target);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float NormalizeFlat(Vec4 *v)
{
    float scale;
    float length;
    float one = 1.0f;

    scale = v->x * v->x + v->z * v->z;
    if (scale < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

static __inline__ float Normalize2(Vec2 *v)
{
    float scale;
    float length;
    float one = 1.0f;

    scale = v->x * v->x + v->y * v->y;
    if (scale < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Orient(Matrix *m, const Vec4 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void FlatDirection(Vec4 *out, const Vec4 *from, const Vec4 *to)
{
    out->x = to->x - from->x;
    out->y = 0.0f;
    out->z = to->z - from->z;
    NormalizeFlat(out);
}

static __inline__ float DotFlat(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void AddScaled(Vec4 *out, const Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void LimitTurn(Vec4 *out, const Vec4 *forward, const Vec4 *wanted, float limit)
{
    Vec3 side;
    float sine;
    float scale;

    if (DotFlat(wanted, forward) >= limit) {
        out->x = wanted->x;
        out->y = wanted->y;
        out->z = wanted->z;
        out->w = 0.0f;
        return;
    }
    sine = sqrtf(1.0f - limit);
    out->x = forward->x * limit;
    out->y = forward->y * limit;
    out->z = forward->z * limit;
    out->w = 0.0f;
    side.x = wanted->x - out->x;
    side.y = wanted->y - out->y;
    side.z = wanted->z - out->z;
    scale = 1.0f / Length(&side);
    if (wanted->z * forward->x - wanted->x * forward->z > 0.0f)
        AddScaled(out, &side, scale * sine);
    else
        AddScaled(out, &side, -scale * sine);
}

static __inline__ void SubtractFlat(Vec4 *v, const Vec4 *amount)
{
    v->x -= amount->x;
    v->z -= amount->z;
}

void func_1C0248(Actor *actor)
{
    Matrix matrix;
    Vec4 wanted;
    const Vec4 *row = &actor->transform.position;
    Player *player;
    unsigned int i;

    actor->mode_step = 1;
    FlatDirection(&wanted, row, func_01ACB0());
    player = &D_0024C650;
    if (func_01ACE0() == player->gadget && player->state == 0x16) {
        Actor *held = player->held;
        Vec2 offset;
        float radius;
        float angle;

        offset.x = player->transform.position.x - held->transform.position.x;
        offset.y = player->transform.position.z - held->transform.position.z;
        radius = Normalize2(&offset);
        angle = atan2f(offset.y, offset.x) + 0.5235988f;
        matrix.forward.x = held->transform.position.x + sinf(angle) * radius;
        matrix.forward.y = 0.0f;
        matrix.forward.z = held->transform.position.z + cosf(angle) * radius;
        SubtractFlat(&matrix.forward, &actor->transform.position);
        NormalizeFlat(&matrix.forward);
    } else {
        row = &actor->transform.forward;
        LimitTurn(&matrix.forward, row, &wanted, 0.98f);
    }
    Orient(&matrix, &D_0022CE08);
    for (i = 0; i < 4; i++) {
        func_083968(actor, &matrix.position, D_0023E6A8[i]);
        matrix.right.w = 0.0f;
        matrix.up.w = 0.0f;
        matrix.forward.w = 0.0f;
        matrix.position.w = 1.0f;
        func_1C13C8(&matrix, actor, 0);
    }
}
