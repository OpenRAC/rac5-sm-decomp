/* RAC5 role
 * Symbol: func_057480
 * Name: UpdateHeroOrientation
 * Kind: descriptive
 * Subsystem: Hero / Movement
 * Confidence: high
 * Behavior: Turns the hero towards a target heading and a target up
 *   direction for one frame. Both are moved by damped springs, at most two
 *   steps per call, and brought back to unit length; the matrix of the hero is
 *   then rebuilt from the up direction and the heading, with the last side
 *   vector blended in when the two are nearly parallel, and copied to the
 *   drawn model.
 * Evidence: LEVEL_01:0x0661A8 calls this function in the update of the hero,
 *   and the last sixteen writes go through the model pointer at 0x59C of the
 *   same record. D_00143F04 is the frame time in seconds and func_13FF70
 *   converts a float to an unsigned integer. What sets the vector at 0x80 is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x057480, LEVEL_21.REL + 0x057480; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x057480 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 value;
    Vec4 target;
    Vec4 rate;
} Direction;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Matrix matrix;
} Model;

typedef struct {
    Matrix matrix;
    char pad040[0x40];
    Vec4 last_right;
    char pad090[0x170];
    Direction heading;
    char pad230[0xC4];
    Direction ground;
    char pad324[0x278];
    Model *model;
} Player;

extern float D_00143F04;

extern float fabsf(float x);
extern unsigned int func_13FF70(float x);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyMatrix(Matrix *out, const Matrix *in)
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

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Lerp(Vec4 *out, const Vec4 *a, const Vec4 *b, float t)
{
    float x = (b->x - a->x) * t + a->x;
    float y = (b->y - a->y) * t + a->y;
    float z = (b->z - a->z) * t + a->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = LengthSquared(v);
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int Least(int a, int b)
{
    return *Min(&a, &b);
}

static __inline__ const unsigned int *MinUnsigned(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int LeastUnsigned(unsigned int a, unsigned int b)
{
    return *MinUnsigned(&a, &b);
}

static __inline__ void SpringUnsigned(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    unsigned int count = LeastUnsigned(func_13FF70(D_00143F04 * 59.998802185058594f), 2);
    unsigned int i;
    float next;

    for (i = 0; i < count; i++) {
        next = (target - *value) * stiffness - *rate * damping;
        *rate += next;
        if (*rate > limit)
            *rate = limit;
        else if (*rate < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static __inline__ void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int count = Least((int)(D_00143F04 * 59.998802185058594f), 2);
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

static __inline__ void UpdateGround(Direction *ground)
{
    Spring(&ground->value.x, &ground->rate.x, ground->target.x, 0.1f, 0.2f, 10000.0f);
    Spring(&ground->value.y, &ground->rate.y, ground->target.y, 0.1f, 0.2f, 10000.0f);
    Spring(&ground->value.z, &ground->rate.z, ground->target.z, 0.1f, 0.2f, 10000.0f);
    Normalize(&ground->value);
    ground->value.w = 0.0f;
}

void func_057480(Player *player)
{
    Vec4 side;
    Direction *ground;

    SpringUnsigned(&player->heading.value.x, &player->heading.rate.x, player->heading.target.x, 0.02f, 0.2f, 10000.0f);
    SpringUnsigned(&player->heading.value.y, &player->heading.rate.y, player->heading.target.y, 0.02f, 0.2f, 10000.0f);
    SpringUnsigned(&player->heading.value.z, &player->heading.rate.z, player->heading.target.z, 0.02f, 0.2f, 10000.0f);
    player->heading.value.w = 0.0f;
    Normalize(&player->heading.value);
    ground = &player->ground;
    UpdateGround(ground);
    if (fabsf(Dot(&player->ground.value, &player->heading.value)) > 0.8f) {
        const Vec4 *last = &player->last_right;

        Lerp(&side, &player->matrix.right, last, 0.10000001f);
    } else {
        Cross(&side, &player->ground.value, &player->heading.value);
        Normalize(&side);
    }
    Copy(&player->matrix.up, &ground->value);
    side.w = 0.0f;
    Cross(&player->matrix.forward, &side, &player->matrix.up);
    Normalize(&player->matrix.forward);
    Cross(&player->matrix.right, &player->matrix.up, &player->matrix.forward);
    Normalize(&player->matrix.right);
    CopyMatrix(&player->model->matrix, &player->matrix);
}
