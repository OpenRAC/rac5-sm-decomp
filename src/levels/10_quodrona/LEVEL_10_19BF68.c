/* RAC5 role
 * Symbol: func_19BF68
 * Name: PlaceAttachedView
 * Kind: inferred
 * Subsystem: Camera / Attached view
 * Confidence: medium
 * Behavior: Places a view record that follows an object. It takes the offset
 *   from the object to a tracked point, blends two local offsets by the
 *   distance along a stored axis, puts the view at the object plus that
 *   offset, and aims it at the tracked point. The pitch follows its target
 *   through a damped angle spring, the yaw is set directly, and the matrix is
 *   rebuilt from both angles. A nonzero second argument first copies the
 *   object matrix and sets both angles directly.
 * Evidence: D_0023E540 is the tracked matrix, D_0022E0A0 and D_0022E0B0 are
 *   the blended offsets, D_0022E0D0 holds the spring settings, and D_00211804
 *   receives a clamped value derived from the same distance. That the record
 *   is a camera is inferred from the pitch and yaw matrices and the aim at the
 *   tracked point.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19BF68; one complete USA placement
 */

/* LEVEL_10.REL:0x19BF68 */
extern float sqrtf(float x);
extern float atan2f(float y, float x);

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix3 {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Matrix3;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct View {
    Matrix matrix;
    char pad40[0x40];
    float pitch;
    float yaw;
    char pad88[4];
    float pitch_speed;
    char pad90[0x70];
    float axis_x;
    float axis_z;
} View;

typedef struct Object {
    Matrix matrix;
    char pad40[0x18];
    View *view;
} Object;

typedef struct SpringSettings {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

extern float D_001F829C;
extern float D_00211804;
extern Matrix3 D_0022E020;
extern Vec3 D_0022E0A0;
extern Vec3 D_0022E0B0;
extern Vec3 D_0022E0C0;
extern SpringSettings D_0022E0D0;
extern Matrix D_0023E540;

extern void func_122058(Matrix *out, float angle);
extern void func_1220E8(Matrix *out, float angle);
extern void func_123238(View *out, Matrix *a, Matrix *b);
extern void func_123AF8(Vec4 *out, Matrix3 *m, Vec4 *v);
extern void func_123C30(Vec4 *out, Matrix *m, Vec3 *v);
extern unsigned int func_1F42D0(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float *Clamp(float *value, float *low, float *high)
{
    if (*value < *low)
        return low;
    if (*value > *high)
        return high;
    return value;
}

static __inline__ unsigned int *Min(unsigned int *a, unsigned int *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ Vec4 *Position(Matrix *m)
{
    return &m->pos;
}

static __inline__ void CopyMatrix(Matrix *to, Matrix *from)
{
    to->forward.x = from->forward.x;
    to->forward.y = from->forward.y;
    to->forward.z = from->forward.z;
    to->forward.w = from->forward.w;
    to->right.x = from->right.x;
    to->right.y = from->right.y;
    to->right.z = from->right.z;
    to->right.w = from->right.w;
    to->up.x = from->up.x;
    to->up.y = from->up.y;
    to->up.z = from->up.z;
    to->up.w = from->up.w;
    to->pos.x = from->pos.x;
    to->pos.y = from->pos.y;
    to->pos.z = from->pos.z;
    to->pos.w = from->pos.w;
}

static __inline__ void Copy(Vec4 *to, Vec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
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

static __inline__ void Lerp(Vec4 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = (b->x - a->x) * k + a->x;
    d->y = (b->y - a->y) * k + a->y;
    d->z = (b->z - a->z) * k + a->z;
}

static __inline__ void SetLength(Vec3 *out, Vec4 *v, float length)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (!(s < 2.384185791015625e-07f)) {
        scale = length / Sqrt(s);
        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ unsigned int StepCount(unsigned int wanted)
{
    unsigned int most = 2;

    return *Min(&wanted, &most);
}

static __inline__ void StepAngleSpring(float *pos, float *vel, float target, SpringSettings *s)
{
    float stiffness = s->stiffness;
    float damping = s->damping;
    float limit = s->limit;
    unsigned int steps = StepCount(func_1F42D0(D_001F829C * 59.998802f));
    unsigned int i;

    for (i = 0; i < steps; i++) {
        float offset = target - *pos;

        if (offset > 3.1415927f)
            offset -= 6.2831855f;
        else if (offset < -3.1415927f)
            offset += 6.2831855f;
        *vel = offset * stiffness - *vel * damping;
        if (*vel > limit)
            *vel = limit;
        else if (*vel < -limit)
            *vel = -limit;
        *pos += *vel;
        if (*pos > 3.1415927f)
            *pos -= 6.2831855f;
        else if (*pos < -3.1415927f)
            *pos += 6.2831855f;
    }
}

void func_19BF68(Object *o, int reset)
{
    View *view = o->view;
    Vec4 offset;
    Vec4 v;
    Matrix3 m;
    Vec4 pos;
    Matrix pitch_matrix;
    Matrix yaw_matrix;
    float along;
    float shift;
    float low;
    float high;
    float near;
    float zero;
    float one;
    float pitch;
    float yaw;

    if (reset)
        CopyMatrix(&view->matrix, &o->matrix);
    Sub(&offset, Position(&D_0023E540), &o->matrix.pos);
    along = offset.x * view->axis_x + offset.z * view->axis_z;
    shift = (along - 8.0f) * 0.016666668f;
    low = -0.033333335f;
    high = 0.033333335f;
    shift = *Clamp(&shift, &low, &high);
    D_00211804 = shift + 0.20000002f;
    near = (10.0f - along) * 0.125f;
    zero = 0.0f;
    one = 1.0f;
    near = *Clamp(&near, &zero, &one);
    Lerp(&v, &D_0022E0B0, &D_0022E0A0, 1.0f - near);
    m = D_0022E020;
    SetLength(&m.forward, &offset, 1.0f);
    Cross(&m.right, &m.up, &m.forward);
    func_123AF8(&v, &m, &v);
    Add(&view->matrix.pos, &o->matrix.pos, &v);
    Sub(&offset, Position(&D_0023E540), &view->matrix.pos);
    Copy(&pos, &view->matrix.pos);
    func_123C30(&v, &D_0023E540, &D_0022E0C0);
    offset.x += v.x;
    offset.y += v.y;
    offset.z += v.z;
    pitch = atan2f(-offset.y, Sqrt(offset.x * offset.x + offset.z * offset.z));
    yaw = atan2f(offset.x, offset.z);
    if (reset) {
        view->pitch = pitch;
        view->yaw = yaw;
    }
    StepAngleSpring(&view->pitch, &view->pitch_speed, pitch, &D_0022E0D0);
    view->yaw = yaw;
    func_122058(&pitch_matrix, view->pitch);
    func_1220E8(&yaw_matrix, view->yaw);
    func_123238(view, &pitch_matrix, &yaw_matrix);
    Copy(&view->matrix.pos, &pos);
}
