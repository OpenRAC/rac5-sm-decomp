/* RAC5 role
 * Symbol: func_014FF8
 * Name: SpringTurnMatrix
 * Kind: descriptive
 * Subsystem: Math / Rotation
 * Confidence: high
 * Behavior: Turns a matrix toward a wanted direction. It returns at once
 *   when the forward vector and the direction are almost perpendicular or
 *   their product is above 1. Otherwise it steps a damped spring on each
 *   forward component and one on the bank angle, whose target is the signed
 *   angle between the vectors times a scale, then normalizes the forward
 *   vector and rebuilds the up and right vectors around it.
 * Evidence: Each spring uses the stiffness, damping and limit of the
 *   settings record and runs one or two steps depending on the frame time in
 *   D_001C269C. func_013CE8 gives the turn side, D_001EB008 is the reference
 *   up vector and func_115010 rotates a vector about an axis. What the matrix
 *   belongs to is unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x014FF8; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x014FF8 */
extern float acosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
} Matrix;

typedef struct SpringSettings {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

typedef struct FrameTime {
    float seconds;
} FrameTime;

extern FrameTime D_001C269C;
extern Vec3 D_001EB008;

extern int func_013CE8(Vec3 *a, Vec3 *b);
extern void func_115010(Vec3 *out, Vec3 *v, Vec3 *axis, float angle);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ int *Min(int *a, int *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ void StepSpring(float *pos, float *vel, float target, SpringSettings *s)
{
    float stiffness = s->stiffness;
    float damping = s->damping;
    float limit = s->limit;
    int most = 2;
    int wanted = (int)(D_001C269C.seconds * 59.998802f);
    int steps = *Min(&wanted, &most);

    if (steps > 0) {
        do {
            *vel = (target - *pos) * stiffness - *vel * damping;
            if (*vel > limit) {
                *vel = limit;
            } else if (*vel < -limit) {
                *vel = -limit;
            }
            *pos += *vel;
        } while (--steps != 0);
    }
}

static __inline__ float DotFlat(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void StepSpring3(Vec3 *pos, Vec3 *vel, Vec3 *target, SpringSettings *s)
{
    StepSpring(&pos->x, &vel->x, target->x, s);
    StepSpring(&pos->y, &vel->y, target->y, s);
    StepSpring(&pos->z, &vel->z, target->z, s);
}

static __inline__ void Normalize(Vec3 *v)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (!(s < 2.384185791015625e-07f)) {
        inv = 1.0f / Sqrt(s);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void func_014FF8(Matrix *m, Vec3 *direction, Vec3 *speed, float *bank, float *bank_speed, SpringSettings *s, float scale)
{
    float dot = DotFlat(&m->forward, direction);
    float angle;

    if (fabsf(dot) < 0.0001f)
        return;
    if (fabsf(dot) > 1.0f)
        return;
    angle = acosf(dot) * scale;
    if (func_013CE8(&m->forward, direction))
        angle = -angle;
    StepSpring3(&m->forward, speed, direction, s);
    Normalize(&m->forward);
    Cross(&m->right, &D_001EB008, &m->forward);
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    StepSpring(bank, bank_speed, angle, s);
    func_115010(&m->up, &m->up, &m->forward, *bank);
    Cross(&m->right, &m->up, &m->forward);
}
