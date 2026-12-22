/* RAC5 role
 * Symbol: func_004830
 * Name: UpdateFollowCameraTurn
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Turns the follow camera for one update. In yaw mode 2 it
 *   measures the angle by which the followed target will have moved around the
 *   camera, follows it with a damped spring and adds the scaled result to the
 *   yaw, or springs the yaw to the direction behind the target when the state
 *   flags ask for it. In pitch mode 2 it finds the pitch step that keeps the
 *   camera at its wanted height, distance and side offset, limits it to the
 *   remaining way to the wanted pitch and smooths it. The turned amounts are
 *   also added to two running totals.
 * Evidence: All data comes from the camera record at D_00143EBC, the angle
 *   comes from atan2f, the wrapping constants are pi and two pi, and
 *   func_0ED2D0 builds the turned direction from an axis with a sine and a
 *   cosine distance. Field names are taken from their use.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x004830, LEVEL_21.REL + 0x004830; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x004830 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_000[0x30];
    Vec3 pos;
    char pad_03C[4];
    unsigned long flags;
    char pad_048[0xC];
    Vec3 forward;
    Vec3 up;
    char pad_06C[0xC];
    float distance;
    char pad_07C[0x10];
    float height;
    char pad_090[0x10];
    float yaw;
    char pad_0A4[0xC];
    int yaw_mode;
    float pitch;
    char pad_0B8[0xC];
    int pitch_mode;
    float wanted_pitch;
    float idle_time;
    char pad_0D0[4];
    float side;
    char pad_0D8[8];
    float pitch_speed;
    float yaw_speed;
    char pad_0E8[0x6C];
    float yaw_scale;
    float turn;
    float turn_speed;
    float wanted_turn;
    float lead;
    float turn_blend;
    Vec3 target;
    char pad_178[0x44];
    Vec3 base;
    char pad_1C8[0xC];
    float input;
    Vec3 matrix[4];
    char pad_208[0xAC];
    float step;
    char pad_2B8[0x9C];
    float total_yaw;
    float total_pitch;
} Camera;

extern struct {
    Camera *camera;
} D_00143EBC;
extern float D_00173CA4;
extern float D_00173CAC;
extern float D_00173CC4;

extern float asinf(float x);
extern float atan2f(float y, float x);
extern float cosf(float x);
extern float fabsf(float x);
extern float sqrtf(float x);
extern float func_001FB0(Vec3 *matrix, Vec3 *direction);
extern void func_0ED2D0(Vec3 *out, const Vec3 *v, const Vec3 *axis, float sine, float cosine);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void SubScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x - b->x * k;
    d->y = a->y - b->y * k;
    d->z = a->z - b->z * k;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline void Flatten(Vec3 *d, const Vec3 *a, const Vec3 *up)
{
    SubScaled(d, a, up, Dot(a, up));
}

static inline float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void SetUnit(Vec3 *d, const Vec3 *a)
{
    float square = Dot(a, a);
    float k = 1.0f / Sqrt(square);

    Scale(d, a, k);
}

static inline unsigned char Normalize(Vec3 *d, const Vec3 *a)
{
    float square = Dot(a, a);

    if (square < 2.384185791015625e-07f)
        return 0;
    Scale(d, a, 1.0f / Sqrt(square));
    return 1;
}

static inline float Wrap(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

static inline void MoveSpring(float *value, float *speed, float target, float damping, float rate)
{
    float offset = *value - target;
    float moved = (*speed + offset * rate) * damping;
    float next = moved + offset * damping;

    *value = next + target;
    *speed = moved - next * rate;
}

static inline void MoveAngle(float *value, float *speed, float target, float damping, float rate)
{
    float offset = Wrap(*value - target);
    float moved = (*speed + offset * rate) * damping;
    float next = moved + offset * damping;

    *speed = moved - next * rate;
    *value = Wrap(next + target);
}

static inline unsigned char IsNegative(float x)
{
    return x < 0.0f;
}

static inline unsigned char SameSign(float a, float b)
{
    unsigned char x = IsNegative(a) ^ 1;

    return x ^ IsNegative(b);
}

static inline float MinAbs(float a, float b)
{
    return fabsf(a) > fabsf(b) ? b : a;
}

static inline float Nearer(float a, float b)
{
    if (SameSign(a, b))
        return MinAbs(a, b);
    return 0.0f;
}

static inline int IsActive(const Camera *camera)
{
    return (unsigned char)(camera->flags >> 13) & 1;
}

static inline int IsFollowing(const Camera *camera)
{
    return (unsigned char)(camera->flags >> 3) & 1;
}

static inline int IsTurned(const Camera *camera)
{
    return (unsigned char)(camera->flags >> 4) & 1;
}

static inline int IsTilted(const Camera *camera)
{
    return (unsigned char)(camera->flags >> 5) & 1;
}

static inline int IsLocked(const Camera *camera)
{
    return (unsigned char)(camera->flags >> 19) & 1;
}

static inline int IsBehind(const Camera *camera)
{
    return (unsigned char)(camera->flags >> 6) & 1;
}

static inline int IsFree(const Camera *camera)
{
    return IsFollowing(camera) && !IsTurned(camera) && !IsTilted(camera) && !IsLocked(camera);
}

static inline float Clamp(float x, float low, float high)
{
    float a = x + low + fabsf(low - x);
    float b = high + high;

    return (a + b - fabsf(b - a)) * 0.25f;
}

void func_004830(void)
{
    Vec3 focus;
    Vec3 center;
    Vec3 delta;
    Vec3 flat;
    Vec3 rise;
    Vec3 dir;
    Vec3 axis;
    Vec3 turned;
    Vec3 high;
    Vec3 cross;
    Vec3 level;
    Vec3 normal;
    Vec3 out;
    Vec3 level2;
    Vec3 normal2;

    if (!IsActive(D_00143EBC.camera))
        return;
    AddScaled(&focus, &D_00143EBC.camera->target, &D_00143EBC.camera->up, 0.3f);
    Sub(&center, &focus, &D_00143EBC.camera->base);
    Sub(&delta, &D_00143EBC.camera->pos, &center);
    Flatten(&flat, &delta, &D_00143EBC.camera->up);
    Sub(&rise, &delta, &flat);
    if (!Normalize(&dir, &flat))
        return;
    if (D_00143EBC.camera->yaw_mode == 2) {
        float angle;
        float turn;

        Scale(&axis, &dir, D_00143EBC.camera->lead * D_00143EBC.camera->distance);
        Add(&turned, &center, &axis);
        Sub(&high, &turned, &focus);
        Flatten(&high, &high, &D_00143EBC.camera->up);
        Cross(&cross, &high, &axis);
        angle = atan2f(Dot(&D_00143EBC.camera->up, &cross), Dot(&high, &axis));
        D_00143EBC.camera->wanted_turn = angle;
        MoveSpring(&D_00143EBC.camera->turn, &D_00143EBC.camera->turn_speed, D_00143EBC.camera->wanted_turn, D_00173CC4, 0.26666668f);
        turn = Nearer(D_00143EBC.camera->turn, angle);
        angle = Lerp(angle, turn, D_00143EBC.camera->turn_blend);
        turn = angle * D_00143EBC.camera->yaw_scale;
        if (D_00143EBC.camera->input > 0.01f) {
            D_00143EBC.camera->flags &= ~0x10UL;
            D_00143EBC.camera->flags &= ~0x20UL;
        }
        if (IsFree(D_00143EBC.camera) || IsBehind(D_00143EBC.camera)) {
            float wanted = Wrap(func_001FB0(D_00143EBC.camera->matrix, &D_00143EBC.camera->forward) - 3.1415927f);
            float old = D_00143EBC.camera->yaw;

            MoveAngle(&D_00143EBC.camera->yaw, &D_00143EBC.camera->yaw_speed, wanted, D_00173CAC, 0.26666668f);
            D_00143EBC.camera->total_yaw = Wrap(D_00143EBC.camera->total_yaw + (D_00143EBC.camera->yaw - old));
        } else {
            D_00143EBC.camera->yaw += turn;
            D_00143EBC.camera->total_yaw = Wrap(D_00143EBC.camera->total_yaw + turn);
            D_00143EBC.camera->yaw_speed = 0.0f;
        }
    }
    if (D_00143EBC.camera->pitch_mode == 2) {
        float height = D_00143EBC.camera->height - 0.3f;
        float pitch = D_00143EBC.camera->wanted_pitch;
        float distance = D_00143EBC.camera->distance;
        float side = D_00143EBC.camera->side;
        float sine;
        float cosine;
        float length;
        float radius;
        float angle;
        float total;
        float step;
        float low;
        float top;
        float square;

        Cross(&axis, &D_00143EBC.camera->up, &delta);
        SetUnit(&axis, &axis);
        cosine = cosf(pitch);
        sine = Sqrt(1.0f - cosine * cosine);
        if (pitch < 0.0f)
            sine = -sine;
        func_0ED2D0(&turned, &delta, &axis, sine * distance + cosine * height, cosine * distance - sine * height);
        length = Length(&delta);
        Scale(&high, &D_00143EBC.camera->up, Dot(&D_00143EBC.camera->base, &D_00143EBC.camera->up));
        SubScaled(&level, &turned, &high, length);
        radius = Length(&level);
        Cross(&normal, &high, &turned);
        angle = asinf(Dot(&normal, &axis) * side / radius);
        Sub(&out, &D_00143EBC.camera->base, &high);
        radius = -Length(&out);
        square = Dot(&flat, &flat);
        if (!(square < 2.384185791015625e-07f))
            Scale(&out, &flat, radius / Sqrt(square));
        Scale(&level2, &turned, side);
        SubScaled(&level2, &level2, &out, length);
        radius = Length(&level2);
        Cross(&normal2, &out, &turned);
        total = angle + asinf(Dot(&normal2, &axis) * side / radius);
        step = D_00143EBC.camera->wanted_pitch - D_00143EBC.camera->pitch;
        if (step > 0.0f) {
            low = 0.0f;
            top = step;
        } else {
            low = step;
            top = 0.0f;
        }
        if (total < low || total > top)
            total = Clamp(total, low, top);
        if (D_00143EBC.camera->idle_time < D_00143EBC.camera->step * 1.5f) {
            float offset = -step;
            float moved = (D_00143EBC.camera->pitch_speed + offset * 0.26666668f) * D_00173CA4;
            float next = moved + offset * D_00173CA4;
            float change = step + next;

            D_00143EBC.camera->pitch_speed = moved - next * 0.26666668f;
            if (fabsf(change) < fabsf(total))
                D_00143EBC.camera->pitch_speed = change;
            else
                total = change;
        } else {
            D_00143EBC.camera->pitch_speed = 0.0f;
        }
        D_00143EBC.camera->pitch += total;
        D_00143EBC.camera->total_pitch += total;
    }
}
