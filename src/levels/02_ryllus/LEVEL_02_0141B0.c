/* RAC5 role
 * Symbol: func_0141B0
 * Name: SpringTurnBasis
 * Kind: descriptive
 * Subsystem: Camera / Orientation
 * Confidence: medium
 * Behavior: Turns the forward axis of a basis toward a target direction.
 *   Every component is moved by a damped spring with a speed limit, once or
 *   twice per call depending on the frame time. When the target lies more than
 *   90 degrees away, the spring aims at the target projected on the plane
 *   across the forward axis, or at the right axis when that projection is too
 *   short. Then the forward axis is normalized and the right and up axes are
 *   rebuilt from a given up vector.
 * Evidence: D_00203F1C is the frame time used by the other spring functions
 *   of this file area. The three settings are used as stiffness, damping and
 *   limit. The sibling function LEVEL_02:0x013A90 does the same for a heading
 *   in the horizontal plane.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0141B0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0141B0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
} Basis;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

extern float D_00203F1C;

extern float sqrtf(float value);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Scale(Vec3 *out, float scale, const Vec3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float inverse = 1.0f / Sqrt(Dot(v, v));

    Scale(v, inverse, v);
}

static __inline__ unsigned char NormalizeSafe(Vec3 *v)
{
    float square = Dot(v, v);
    float inverse;

    if (square < 2.3841858e-07f) {
        return 0;
    }
    inverse = 1.0f / sqrtf(square);
    v->x = inverse * v->x;
    v->y = inverse * v->y;
    v->z = inverse * v->z;
    return 1;
}

static __inline__ void NormalizeAxis(Vec3 *v)
{
    float square = Dot(v, v);
    float inverse;

    if (square < 2.3841858e-07f) {
        return;
    }
    inverse = 1.0f / sqrtf(square);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Spring(float *position, float *velocity, float target, float stiffness, float damping, float limit, int steps)
{
    float speed;

    if (steps > 0) {
        do {
            speed = (target - *position) * stiffness - *velocity * damping;
            *velocity = speed;
            if (limit < speed) {
                *velocity = limit;
            } else if (speed < -limit) {
                *velocity = -limit;
            }
            steps--;
            *position = *position + *velocity;
        } while (steps != 0);
    }
}

static __inline__ void StepSpring(float *position, float *velocity, float target, SpringSettings *spring)
{
    int steps = (int)(D_00203F1C * 59.998802f);
    int most = 2;

    Spring(position, velocity, target, spring->stiffness, spring->damping, spring->limit, *Min(&steps, &most));
}

static __inline__ void SpringVector(Vec3 *position, Vec3 *velocity, const Vec3 *target, SpringSettings *spring)
{
    StepSpring(&position->x, &velocity->x, target->x, spring);
    StepSpring(&position->y, &velocity->y, target->y, spring);
    StepSpring(&position->z, &velocity->z, target->z, spring);
}

void func_0141B0(Basis *basis, Vec3 *velocity, const Vec3 *target, SpringSettings *spring, const Vec3 *up)
{
    float dot = Dot(&basis->forward, target);

    if (dot < 0.0f) {
        Vec3 side;

        AddScaled(&side, target, &basis->forward, -dot);
        if (!NormalizeSafe(&side)) {
            Copy(&side, &basis->right);
        }
        SpringVector(&basis->forward, velocity, &side, spring);
    } else {
        SpringVector(&basis->forward, velocity, target, spring);
    }
    Normalize(&basis->forward);
    Cross(&basis->right, up, &basis->forward);
    basis->right_w = 0.0f;
    NormalizeAxis(&basis->right);
    Cross(&basis->up, &basis->forward, &basis->right);
    basis->up_w = 0.0f;
}
