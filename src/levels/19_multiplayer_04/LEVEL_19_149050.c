/* RAC5 role
 * Symbol: func_149050
 * Name: TurnFollowerTowardPath
 * Kind: descriptive
 * Subsystem: Actors / Follower steering
 * Confidence: medium
 * Behavior: Turns a follower object toward a point on the recorded path of
 *   the player that its target belongs to; the point lies further along when
 *   the target is farther away. The direction stored in its data is rotated
 *   toward the wanted one by an angle spring whose strength grows with a
 *   second spring, and nothing happens when the two already agree within one
 *   degree. The object matrix is then rebuilt with a level forward axis from
 *   the stored direction.
 * Evidence: The path at 0xB3C and the height at 0x2DC of the player record
 *   are read through the data of the target object, and func_028270
 *   interpolates the path with the step table D_001E40D8. The springs use the
 *   setups D_001D4670 and D_001D4680 and the frame time D_0019BEA4,
 *   func_1031B8 measures the angle and func_043580 rotates the direction.
 *   Which class uses it is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x149050; one complete USA placement
 */

/* LEVEL_19.REL:0x149050 */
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
    float stiffness;
    float damping;
    float limit;
} SpringSetup;

typedef struct {
    char pad000[0x2DC];
    float height;
    char pad2E0[0x85C];
    float path[4];
} Player;

typedef struct Object Object;

typedef struct {
    Player *player;
    Object *target;
    char pad08[4];
    float turnRate;
    char pad10[0x28];
    Vec4 wanted;
    Vec4 direction;
    float gain;
    float gainRate;
} FollowerData;

struct Object {
    Matrix matrix;
    char pad40[0x18];
    FollowerData *data;
};

extern float D_0019BEA4;
extern Vec4 D_001CDF48;
extern SpringSetup D_001D4670;
extern SpringSetup D_001D4680;
extern float D_001E40D8[];

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_028270(float *path, float *out, unsigned int step, float *table);
extern void func_043580(Vec4 *out, Vec4 *vector, const Vec4 *other, float angle);
extern float func_1031B8(const Vec4 *a, const Vec4 *b, int normalized);
extern unsigned int func_197EE0(float x);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void NormalizeSafe(Vec4 *v)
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

static inline void Offset(Vec4 *out, const Vec4 *v, float d)
{
    out->x = v->x + d;
    out->y = v->y + d;
    out->z = v->z + d;
    out->w = 0.0f;
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline const unsigned int *MinUnsigned(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_0019BEA4 * 59.998802185058594f);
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

static inline void WrapAngle(float *angle)
{
    if (*angle > 3.1415927410125732f)
        *angle -= 6.2831854820251465f;
    else if (*angle < -3.1415927410125732f)
        *angle += 6.2831854820251465f;
}

static inline unsigned int MinValue(unsigned int a, unsigned int b)
{
    return *MinUnsigned(&a, &b);
}

static inline void SpringAngle(float *angle, float *rate, float target, float stiffness, float damping, float limit)
{
    unsigned int count = MinValue(func_197EE0(D_0019BEA4 * 59.998802185058594f), 2);
    unsigned int i;
    float next;

    for (i = 0; i < count; i++) {
        next = target - *angle;
        WrapAngle(&next);
        next = next * stiffness - *rate * damping;
        *rate = next;
        if (next > limit)
            *rate = limit;
        else if (next < -limit)
            *rate = -limit;
        *angle += *rate;
        WrapAngle(angle);
    }
}

static inline float Distance(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return Sqrt(x * x + y * y + z * z);
}

static inline void Set(Vec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Cross(Vec4 *o, const Vec4 *a, const Vec4 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline void CompleteBasis(Matrix *m, const Vec4 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    NormalizeSafe(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static inline void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline float Zero(void)
{
    float zero = 0.0f;

    return zero;
}

static inline void SetForward4(Matrix *m, float x, float z)
{
    float y = 0.0f;
    float w = y;

    m->forward.x = x;
    m->forward.y = y;
    m->forward.z = z;
    m->forward.w = w;
}

static inline void SetForward(Matrix *m, float x, float y, float z, float w)
{
    m->forward.x = x;
    m->forward.y = y;
    m->forward.z = z;
    m->forward.w = w;
}

static inline void SetForward2(Matrix *m, float x, float z, float zero)
{
    m->forward.x = x;
    m->forward.y = zero;
    m->forward.z = z;
    m->forward.w = zero;
}

static inline void SetForward3(Matrix *m, const Vec4 *v, float zero)
{
    m->forward.x = v->x;
    m->forward.y = zero;
    m->forward.z = v->z;
    m->forward.w = zero;
}

static inline void CompleteBasis2(Object *object, const Vec4 *up)
{
    Cross(&object->matrix.right, up, &object->matrix.forward);
    object->matrix.right.w = 0.0f;
    NormalizeSafe(&object->matrix.right);
    Cross(&object->matrix.up, &object->matrix.forward, &object->matrix.right);
    object->matrix.up.w = 0.0f;
}

static inline void CompleteBasis3(Vec4 *right, Vec4 *up, Vec4 *forward, const Vec4 *world)
{
    Cross(right, world, forward);
    right->w = 0.0f;
    NormalizeSafe(right);
    Cross(up, forward, right);
    up->w = 0.0f;
}

void func_149050(Object *object)
{
    FollowerData *data = object->data;
    Object *target = data->target;
    Player *player = target->data->player;
    float spot[2];
    Vec4 goal;
    Vec4 from;
    Vec4 away;
    Vec4 *vector;
    float angle;
    Matrix *matrix;
    float gain;
    float turned;
    unsigned int step;

    step = func_197EE0(Distance(&target->matrix.position, &object->matrix.position) * 0.1f);
    func_028270(player->path, spot, step, D_001E40D8);
    goal.x = spot[0];
    goal.z = spot[1];
    goal.y = player->height + 0.5f;
    Copy(&from, &object->matrix.position);
    from.y += 1.3f;
    Subtract(&data->wanted, &goal, &from);
    NormalizeSafe(&data->wanted);
    angle = func_1031B8(&data->direction, &data->wanted, 1);
    vector = &data->direction;
    gain = 1.0f;
    if (fabsf(angle) < 0.017000000923871994f)
        return;
    if (fabsf(angle) > 3.1241393089294434f) {
        Offset(&away, &data->direction, 0.0010000000474974513f);
        vector = &away;
    }
    Spring(&data->gain, &data->gainRate, gain, D_001D4670.stiffness, D_001D4670.damping, D_001D4670.limit);
    turned = 0.0f;
    gain = data->gain;
    SpringAngle(&turned, &data->turnRate, angle, gain * D_001D4680.stiffness, D_001D4680.damping, D_001D4680.limit);
    func_043580(&data->direction, vector, &data->wanted, turned);
    NormalizeSafe(&data->direction);
    matrix = &object->matrix;
    matrix->forward.x = data->direction.x;
    matrix->forward.z = data->direction.z;
    matrix->forward.y = matrix->forward.w = 0.0f;
    NormalizeSafe(&matrix->forward);
    CompleteBasis(matrix, &D_001CDF48);
}
