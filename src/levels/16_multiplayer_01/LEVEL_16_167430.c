/* RAC5 role
 * Symbol: func_167430
 * Name: tumble__PowerCell
 * Kind: descriptive
 * Subsystem: PowerCell / Animation
 * Confidence: high
 * Behavior: Turns a PowerCell around a wandering axis. The model turns by
 *   the current angle times the given scale around the current axis. Damped
 *   springs then move the axis toward a target axis and the angle toward
 *   4.712389, once for each elapsed sixtieth of a second and at most twice.
 *   The axis is made a unit vector again. When its dot product with the target
 *   is above 0.93, a new random unit vector becomes the target.
 * Evidence: Called twice by the update callback of PowerCell
 *   (LEVEL_16:0x1662D0). The stiffness 0.01, the damping 0.2 and the speed
 *   limit are read from D_001D6678 and D_0019AD24 is the frame time.
 *   func_1038C0 builds a rotation from an axis and an angle, func_1040F8
 *   multiplies matrices.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x167430; one complete USA placement
 */

/* LEVEL_16.REL:0x167430 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

typedef struct {
    char pad_00[0x10];
    Vec3 axis;
    float angle;
    Vec3 target;
    Vec3 axis_speed;
    float angle_speed;
} CellData;

typedef struct {
    char pad_00[0x58];
    CellData *data;
} Cell;

extern float D_0019AD24;
extern SpringSettings D_001D6678;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_1038C0(void *out, const Vec3 *axis, float angle);
extern void func_1040F8(Cell *out, Cell *matrix, void *turn);

static __inline__ const int *MinRef(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int Min(int a, int b)
{
    return *MinRef(&a, &b);
}

static __inline__ void StepSpring(float *value, float target, float *speed, float stiffness, float damping, float limit)
{
    int count = Min((int)(D_0019AD24 * 59.998802f), 2);
    int i;

    for (i = 0; i < count; i++) {
        *speed = (target - *value) * stiffness - *speed * damping;
        if (*speed > limit)
            *speed = limit;
        else if (*speed < -limit)
            *speed = -limit;
        *value += *speed;
    }
}

static __inline__ void StepSpring3(Vec3 *value, Vec3 *speed, const Vec3 *target, const SpringSettings *spring)
{
    StepSpring(&value->x, target->x, &speed->x, spring->stiffness, spring->damping, spring->limit);
    StepSpring(&value->y, target->y, &speed->y, spring->stiffness, spring->damping, spring->limit);
    StepSpring(&value->z, target->z, &speed->z, spring->stiffness, spring->damping, spring->limit);
}

static __inline__ float Dot3(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(squared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ float SinFromCos(float angle, float c)
{
    float squared = 1.0f - c * c;
    float s = sqrtf(squared);

    if (angle < 0.0f)
        s = -s;
    return s;
}

static __inline__ void RandomDirection(Vec3 *v)
{
    float angle;
    float c;
    float s;
    float squared;
    float radius;

    v->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-9f - 3.1415927f;
    c = cosf(angle);
    s = SinFromCos(angle, c);
    squared = 1.0f - v->z * v->z;
    radius = sqrtf(squared);
    v->x = c * radius;
    v->y = s * radius;
}

void func_167430(Cell *cell, float scale)
{
    CellData *data = cell->data;
    float turn[12];

    func_1038C0(turn, &data->axis, data->angle * scale);
    func_1040F8(cell, cell, turn);
    StepSpring3(&data->axis, &data->axis_speed, &data->target, &D_001D6678);
    StepSpring(&data->angle, 4.712389f, &data->angle_speed, D_001D6678.stiffness, D_001D6678.damping, D_001D6678.limit);
    Normalize(&data->axis);
    if (Dot3(&data->axis, &data->target) > 0.93f)
        RandomDirection(&data->target);
}
