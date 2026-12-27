/* RAC5 role
 * Symbol: func_038330
 * Name: UpdateSwing
 * Kind: descriptive
 * Subsystem: Props / Swinging objects
 * Confidence: medium
 * Behavior: Moves a hanging object about its hinge. While a push timer is
 *   above 0.1 the angle follows its target through a damped spring; afterwards
 *   it follows a third of the target until the up axis is within 0.02 of
 *   vertical, then the object is squared to the world up vector and placed on
 *   the hinge. Returns 0 when the swing is inactive or already upright.
 * Evidence: The spring constants stiffness, damping and speed limit are the
 *   three floats at D_00222B48 and the step count is the frame time at
 *   D_00203F1C times 60, capped at 2. The matrix is rebuilt with
 *   VEC_MultiplyMatrix4By3 and the object hangs 0.196 units below the hinge
 *   along its up axis.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x038440
 */

/* LEVEL_02.REL:0x038440 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right_00;
    float pad_0C;
    Vec3 up_10;
    float pad_1C;
    Vec3 dir_20;
    float pad_2C;
    Vec3 pos_30;
    float pad_3C;
} Matrix4;

typedef struct {
    float m[12];
} Matrix3;

typedef struct {
    char pad_00[0x1C];
    Vec3 axis_1C;
    float angle_28;
    Vec3 hinge_2C;
    char pad_38[4];
    float push_3C;
    char pad_40[4];
    float target_44;
    float speed_48;
    char pad_4C[5];
    unsigned char active_51;
} Swing;

typedef struct {
    float stiffness_00;
    float damping_04;
    float limit_08;
} Spring;

extern float sqrtf(float x);
extern float fabsf(float x);
extern float D_00203F1C;
extern Spring D_00222B48;
extern Vec3 D_0022CE08;

extern void func_12A328(Matrix3 *m, Vec3 *axis, float angle);
extern void func_12BD50(Matrix4 *out, Matrix4 *a, Matrix3 *b);

static __inline__ int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int FrameSteps(void)
{
    int steps = (int)(D_00203F1C * 59.998802f);
    int limit = 2;

    return *Min(&steps, &limit);
}

static __inline__ void StepSpring(float *x, float *v, float target, int steps, float stiffness, float damping, float limit)
{
    int i;

    for (i = 0; i < steps; i++) {
        *v = (target - *x) * stiffness - *v * damping;
        if (*v > limit) {
            *v = limit;
        } else if (*v < -limit) {
            *v = -limit;
        }
        *x += *v;
    }
}

static __inline__ int IsNear(float a, float b, float eps)
{
    return fabsf(a - b) <= eps;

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

static __inline__ void Normalize(Vec3 *v)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(s < 2.3841858e-07f)) {
        float length = sqrtf(s);
        float k = 1.0f / length;

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Rebuild(Matrix4 *m, Swing *s)
{
    Matrix3 turn;

    func_12A328(&turn, &s->axis_1C, s->angle_28);
    func_12BD50(m, m, &turn);
    AddScaled(&m->pos_30, &s->hinge_2C, &m->up_10, -0.196f);
}

int func_038330(Matrix4 *m, Swing *s)
{
    if (!s->active_51) {
        return 0;
    }
    if (s->push_3C > (0.10000001f * STEP)) {
        StepSpring(&s->angle_28, &s->speed_48, s->target_44, FrameSteps(), D_00222B48.stiffness_00, D_00222B48.damping_04, D_00222B48.limit_08);
        Rebuild(m, s);
        return 1;
    }
    if (!(unsigned char)IsNear(m->up_10.y, 1.0f, 0.02f)) {
        StepSpring(&s->angle_28, &s->speed_48, s->target_44 * 0.33f, FrameSteps(), D_00222B48.stiffness_00, D_00222B48.damping_04, D_00222B48.limit_08);
        Rebuild(m, s);
        return 1;
    }
    if (m->up_10.y != 1.0f) {
        Copy(&m->up_10, &D_0022CE08);
        Cross(&m->dir_20, &m->right_00, &m->up_10);
        Normalize(&m->dir_20);
        Cross(&m->right_00, &m->up_10, &m->dir_20);
        Copy(&m->pos_30, &s->hinge_2C);
        return 1;
    }
    return 0;

}
