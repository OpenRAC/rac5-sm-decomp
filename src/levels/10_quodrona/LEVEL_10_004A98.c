/* RAC5 role
 * Symbol: func_004A98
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
 * Evidence: All data comes from the camera record at D_001F8254, the angle
 *   comes from atan2f, the wrapping constants are pi and two pi, and
 *   func_1272B0 builds the turned direction from an axis with a sine and a
 *   cosine distance. Field names are taken from their use.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x004A98; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x004A98 */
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
} D_001F8254;
extern float D_00234F24;
extern float D_00234F2C;
extern float D_00234F44;

extern float asinf(float x);
extern float atan2f(float y, float x);
extern float cosf(float x);
extern float fabsf(float x);
extern float sqrtf(float x);
extern float func_002208(Vec3 *matrix, Vec3 *direction);
extern void func_1272B0(Vec3 *out, const Vec3 *v, const Vec3 *axis, float sine, float cosine);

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

void func_004A98(void)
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

    if (!IsActive(D_001F8254.camera))
        return;
    AddScaled(&focus, &D_001F8254.camera->target, &D_001F8254.camera->up, 0.3f);
    Sub(&center, &focus, &D_001F8254.camera->base);
    Sub(&delta, &D_001F8254.camera->pos, &center);
    Flatten(&flat, &delta, &D_001F8254.camera->up);
    Sub(&rise, &delta, &flat);
    if (!Normalize(&dir, &flat))
        return;
    if (D_001F8254.camera->yaw_mode == 2) {
        float angle;
        float turn;

        Scale(&axis, &dir, D_001F8254.camera->lead * D_001F8254.camera->distance);
        Add(&turned, &center, &axis);
        Sub(&high, &turned, &focus);
        Flatten(&high, &high, &D_001F8254.camera->up);
        Cross(&cross, &high, &axis);
        angle = atan2f(Dot(&D_001F8254.camera->up, &cross), Dot(&high, &axis));
        D_001F8254.camera->wanted_turn = angle;
        MoveSpring(&D_001F8254.camera->turn, &D_001F8254.camera->turn_speed, D_001F8254.camera->wanted_turn, D_00234F44, 0.26666668f);
        turn = Nearer(D_001F8254.camera->turn, angle);
        angle = Lerp(angle, turn, D_001F8254.camera->turn_blend);
        turn = angle * D_001F8254.camera->yaw_scale;
        if (D_001F8254.camera->input > 0.01f) {
            D_001F8254.camera->flags &= ~0x10UL;
            D_001F8254.camera->flags &= ~0x20UL;
        }
        if (IsFree(D_001F8254.camera) || IsBehind(D_001F8254.camera)) {
            float wanted = Wrap(func_002208(D_001F8254.camera->matrix, &D_001F8254.camera->forward) - 3.1415927f);
            float old = D_001F8254.camera->yaw;

            MoveAngle(&D_001F8254.camera->yaw, &D_001F8254.camera->yaw_speed, wanted, D_00234F2C, 0.26666668f);
            D_001F8254.camera->total_yaw = Wrap(D_001F8254.camera->total_yaw + (D_001F8254.camera->yaw - old));
        } else {
            D_001F8254.camera->yaw += turn;
            D_001F8254.camera->total_yaw = Wrap(D_001F8254.camera->total_yaw + turn);
            D_001F8254.camera->yaw_speed = 0.0f;
        }
    }
    if (D_001F8254.camera->pitch_mode == 2) {
        float height = D_001F8254.camera->height - 0.3f;
        float pitch = D_001F8254.camera->wanted_pitch;
        float distance = D_001F8254.camera->distance;
        float side = D_001F8254.camera->side;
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

        Cross(&axis, &D_001F8254.camera->up, &delta);
        SetUnit(&axis, &axis);
        cosine = cosf(pitch);
        sine = Sqrt(1.0f - cosine * cosine);
        if (pitch < 0.0f)
            sine = -sine;
        func_1272B0(&turned, &delta, &axis, sine * distance + cosine * height, cosine * distance - sine * height);
        length = Length(&delta);
        Scale(&high, &D_001F8254.camera->up, Dot(&D_001F8254.camera->base, &D_001F8254.camera->up));
        SubScaled(&level, &turned, &high, length);
        radius = Length(&level);
        Cross(&normal, &high, &turned);
        angle = asinf(Dot(&normal, &axis) * side / radius);
        Sub(&out, &D_001F8254.camera->base, &high);
        radius = -Length(&out);
        square = Dot(&flat, &flat);
        if (!(square < 2.384185791015625e-07f))
            Scale(&out, &flat, radius / Sqrt(square));
        Scale(&level2, &turned, side);
        SubScaled(&level2, &level2, &out, length);
        radius = Length(&level2);
        Cross(&normal2, &out, &turned);
        total = angle + asinf(Dot(&normal2, &axis) * side / radius);
        step = D_001F8254.camera->wanted_pitch - D_001F8254.camera->pitch;
        if (step > 0.0f) {
            low = 0.0f;
            top = step;
        } else {
            low = step;
            top = 0.0f;
        }
        if (total < low || total > top)
            total = Clamp(total, low, top);
        if (D_001F8254.camera->idle_time < D_001F8254.camera->step * 1.5f) {
            float offset = -step;
            float moved = (D_001F8254.camera->pitch_speed + offset * 0.26666668f) * D_00234F24;
            float next = moved + offset * D_00234F24;
            float change = step + next;

            D_001F8254.camera->pitch_speed = moved - next * 0.26666668f;
            if (fabsf(change) < fabsf(total))
                D_001F8254.camera->pitch_speed = change;
            else
                total = change;
        } else {
            D_001F8254.camera->pitch_speed = 0.0f;
        }
        D_001F8254.camera->pitch += total;
        D_001F8254.camera->total_pitch += total;
    }
}
