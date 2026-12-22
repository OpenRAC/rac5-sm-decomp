/* RAC5 role
 * Symbol: func_0303F8
 * Name: UpdatePlayerTilt
 * Kind: descriptive
 * Subsystem: Player / Orientation
 * Confidence: high
 * Behavior: Moves the up vector of the player toward its target up vector
 *   and rebuilds the rotation of the body from it. When the two are less than
 *   179 degrees apart each component follows a damped spring with a speed
 *   limit, up to two steps a frame; otherwise the vector is turned by angle
 *   through func_03E448. The normalized up vector is crossed with the old
 *   forward row to give a new right and forward row, and the position of the
 *   player is written as the last row.
 * Evidence: func_0E9578 has the arithmetic of the boot function
 *   VEC_AngleBetweenVectors, and func_03E448 reads the same record of up,
 *   target, rate and spring factors at +0x2F4. D_00143F04 is the frame time in
 *   seconds, used with 59.9988 to count the steps. That the second row is the
 *   up vector is taken from this use.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0303F8, LEVEL_21.REL + 0x0303F8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0303F8 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Basis {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Basis;

typedef union Matrix {
    Basis m;
    Vec4 rows[4];
} Matrix;

typedef struct Tilt {
    Vec4 up;
    Vec4 target;
    Vec4 rate;
    float stiffness;
    float damping;
    float limit;
} Tilt;

typedef struct Player {
    char pad000[0x30];
    Vec4 pos;
    char pad040[0x2B4];
    Tilt tilt;
    char pad330[0x26C];
    Matrix *body;
} Player;

extern float D_00143F04;
extern float sqrtf(float x);
extern float fabsf(float x);
extern float func_0E9578(const Vec4 *a, const Vec4 *b, int normalized);
extern void func_03E448(Player *p, float target);

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_00143F04 * 59.998802185058594f);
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

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Set(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static inline void Set3(Vec4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (!(square < 2.3841858e-7f)) {
        scale = 1.0f / Sqrt(square);
        Set3(v, v->x * scale, v->y * scale, v->z * scale);
    }
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Copy3(Vec4 *to, const Vec4 *from, float w)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = w;
}

static inline void CopyMatrix(Matrix *to, const Matrix *from)
{
    to->m.forward.x = from->m.forward.x;
    to->m.forward.y = from->m.forward.y;
    to->m.forward.z = from->m.forward.z;
    to->m.forward.w = from->m.forward.w;
    to->m.right.x = from->m.right.x;
    to->m.right.y = from->m.right.y;
    to->m.right.z = from->m.right.z;
    to->m.right.w = from->m.right.w;
    to->m.up.x = from->m.up.x;
    to->m.up.y = from->m.up.y;
    to->m.up.z = from->m.up.z;
    to->m.up.w = from->m.up.w;
    to->m.pos.x = from->m.pos.x;
    to->m.pos.y = from->m.pos.y;
    to->m.pos.z = from->m.pos.z;
    to->m.pos.w = from->m.pos.w;
}

void func_0303F8(Player *p)
{
    Matrix basis;
    Tilt *tilt = &p->tilt;
    float angle;
    int i;

    angle = fabsf(func_0E9578(&tilt->up, &tilt->target, 1));
    if (angle < 3.1241393f) {
        Spring(&tilt->up.x, &tilt->rate.x, tilt->target.x, tilt->stiffness, tilt->damping, tilt->limit);
        Spring(&tilt->up.y, &tilt->rate.y, tilt->target.y, tilt->stiffness, tilt->damping, tilt->limit);
        Spring(&tilt->up.z, &tilt->rate.z, tilt->target.z, tilt->stiffness, tilt->damping, tilt->limit);
    } else {
        func_03E448(p, angle);
    }
    Normalize(&tilt->up);
    tilt->up.w = 0.0f;
    Set(&basis.m.up, tilt->up.x, tilt->up.y, tilt->up.z, tilt->up.w);
    Cross(&basis.m.right, &basis.m.up, &p->body->m.forward);
    Normalize(&basis.m.right);
    Cross(&basis.m.forward, &basis.m.right, &basis.m.up);
    CopyMatrix(p->body, &basis);
    for (i = 0; i < 3; i++)
        Copy3(&p->body->rows[i], &basis.rows[i], 0.0f);
    Copy3(&p->body->m.pos, &p->pos, 1.0f);
}
