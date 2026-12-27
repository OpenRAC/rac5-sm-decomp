/* RAC5 role
 * Symbol: func_050080
 * Name: UpdateHeroRouteOrientation
 * Kind: inferred
 * Subsystem: Hero / Route motion
 * Confidence: medium
 * Behavior: Turns the hero while it moves along a route. The wanted heading,
 *   raised by a clamped climb value in state 4, is normalized and the forward
 *   axis moves toward it by a fifth or by three tenths; the right and up axes
 *   are rebuilt from the world up vector and the matrix is copied to the
 *   visible actor. A roll target is computed from the turn speed and a lean
 *   angle that depends on the state, and an angular spring moves toward it for
 *   at most two steps. The actor is then rolled around its forward axis,
 *   placed at the hero's height, and turned by two more stored angles around
 *   its up and right axes.
 * Evidence: The state D_001810A8 and its nine smoothing records are the ones
 *   set up by the function at LEVEL_01:0x05D5C0. func_0E9930 builds a rotation
 *   from an axis and an angle, func_0EADC0 transforms a vector by a matrix and
 *   func_13FF70 is fptoui. The lean angles are 36 to 18 degrees in state 2 and
 *   68 to 35 degrees otherwise. The names of the states are not known.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x050170
 */

/* LEVEL_15.REL:0x050170 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    Vec4 position;
} Matrix;

typedef struct {
    float value;
    float target;
    float velocity;
    float gain;
    float damping;
    float limit;
} Smoother;

typedef struct {
    char pad000[0x50];
    Smoother smoothers[9];
    char pad128[0x0C];
    float climb;
} RouteState;

typedef struct {
    Matrix matrix;
} Actor;

typedef struct {
    Matrix matrix;
    char pad040[0xC8];
    unsigned short state;
    char pad10A[0xF6];
    Vec4 heading;
    char pad210[0x38C];
    Actor *actor;
    char pad5A0[0x3F4];
    float height;
} Hero;

extern float D_00143F04;
extern float D_001495AC;
extern Vec4 D_0016C608;
extern RouteState D_001810A8;

extern float fmodf(float x, float y);
extern float sqrtf(float x);
extern void func_0E9930(Matrix *out, float x, float y, float z, float angle);
extern void func_0EADC0(Vec4 *out, Matrix *matrix, Vec4 *in);
extern unsigned int func_13FF70(float value);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Dot(Vec4 *a, Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void CopyVec3(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = Dot(v, v);
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

static __inline__ void TurnForward(Matrix *matrix, Vec4 *wanted, float t)
{
    Vec4 *out = &matrix->forward;

    out->x = Lerp(matrix->forward.x, wanted->x, t);
    out->y = Lerp(matrix->forward.y, wanted->y, t);
    out->z = Lerp(matrix->forward.z, wanted->z, t);
    Normalize(out);
}

static __inline__ void CopyMatrix(Matrix *out, Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

static __inline__ float *ClampRef(float *value, float *low, float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ float Clamp(float value, float low, float high)
{
    value = *ClampRef(&value, &low, &high);
    return value;
}

static __inline__ float LeanAngle(Hero *hero, float amount)
{
    float low = 0.0f;
    float high = 1.0f;

    amount = *ClampRef(&amount, &low, &high);
    if (hero->state == 2)
        return amount * -0.31415927f + 0.62831855f;
    return amount * -0.57595867f + 1.186824f;
}

static __inline__ unsigned int *MinRef(unsigned int *a, unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int Min(unsigned int a, unsigned int b)
{
    return *MinRef(&a, &b);
}

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    else if (angle >= 3.1415927f)
        angle -= 6.2831855f;
    return angle;
}

static __inline__ void StepAngle(float *value, float *velocity, float target, float gain, float damping, float limit,
                                 unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        float difference = target - *value;

        if (difference > 3.1415927f)
            difference -= 6.2831855f;
        else if (difference < -3.1415927f)
            difference += 6.2831855f;
        *velocity = difference * gain - *velocity * damping;
        if (*velocity > limit)
            *velocity = limit;
        else if (*velocity < -limit)
            *velocity = -limit;
        *value += *velocity;
        if (*value > 3.1415927f)
            *value -= 6.2831855f;
        else if (*value < -3.1415927f)
            *value += 6.2831855f;
    }
}

void func_050080(Hero *hero)
{
    Vec4 wanted;
    Matrix rotation;
    Matrix *matrix = &hero->matrix;
    float turn;
    float angle;
    float target;
    float gain;
    float damping;
    float limit;
    float *value;
    float *velocity;
    unsigned int count;

    if (hero->state == 4) {
        CopyVec3(&wanted, &hero->heading);
        wanted.y += Clamp(D_001810A8.climb / 0.16f, -1.0f, 1.0f) * 0.6f;
        Normalize(&wanted);
        wanted.w = 0.0f;
        TurnForward(matrix, &wanted, 0.24f);
    } else {
        wanted.x = hero->heading.x;
        wanted.y = hero->heading.y;
        wanted.z = hero->heading.z;
        wanted.w = 0.0f;
        Normalize(&wanted);
        TurnForward(matrix, &wanted, (0.3f * STEP));
    }
    matrix->forward.w = 0.0f;
    Cross(&matrix->right, &D_0016C608, &matrix->forward);
    matrix->right.w = 0.0f;
    Normalize(&matrix->right);
    Cross(&matrix->up, &matrix->forward, &matrix->right);
    matrix->up.w = 0.0f;
    CopyMatrix(&hero->actor->matrix, matrix);

    turn = D_001810A8.smoothers[0].value;
    if (hero->state != 3)
        turn *= 0.75f;
    angle = LeanAngle(hero, turn / 0.5235988f);
    target = -(turn / D_001495AC) * angle;
    limit = D_001810A8.smoothers[2].limit;
    gain = D_001810A8.smoothers[2].gain;
    damping = D_001810A8.smoothers[2].damping;
    velocity = &D_001810A8.smoothers[2].velocity;
    value = &D_001810A8.smoothers[2].value;
    count = Min(func_13FF70(D_00143F04 * 59.998802f), 2);
    StepAngle(value, velocity, target, gain, damping, limit, count);

    matrix = &hero->actor->matrix;
    func_0E9930(&rotation, matrix->forward.x, matrix->forward.y, matrix->forward.z, D_001810A8.smoothers[2].value);
    matrix->right.w = matrix->up.w = 0.0f;
    func_0EADC0(&matrix->right, &rotation, &matrix->right);
    func_0EADC0(&matrix->up, &rotation, &matrix->up);
    matrix->right.w = matrix->up.w = 0.0f;
    matrix->position.y += hero->height + 1.0f;
    Subtract(&matrix->position, &matrix->position, &matrix->up);
    func_0E9930(&rotation, matrix->up.x, matrix->up.y, matrix->up.z, WrapAngle(D_001810A8.smoothers[6].value));
    matrix->right.w = matrix->forward.w = 0.0f;
    func_0EADC0(&matrix->forward, &rotation, &matrix->forward);
    func_0EADC0(&matrix->right, &rotation, &matrix->right);
    matrix->right.w = matrix->forward.w = 0.0f;
    func_0E9930(&rotation, matrix->right.x, matrix->right.y, matrix->right.z, WrapAngle(D_001810A8.smoothers[7].value));
    matrix->up.w = matrix->forward.w = 0.0f;
    func_0EADC0(&matrix->forward, &rotation, &matrix->forward);
    func_0EADC0(&matrix->up, &rotation, &matrix->up);
    matrix->up.w = matrix->forward.w = 0.0f;
    matrix->position.w = 1.0f;
}
