/* RAC5 role
 * Symbol: func_177D50
 * Name: BuildPathFollowerMatrix
 * Kind: descriptive
 * Subsystem: Level objects / Path following
 * Confidence: high
 * Behavior: Interpolates the path point for the progress value, wraps or
 *   stops at the path ends, and mixes the point with the last position by a
 *   smoothing percentage unless the caller asks to snap. It points the matrix
 *   along the motion with the up vector D_00217E88, adds a sine sway whose
 *   size, speed and phase come from random bytes of the follower, scales the
 *   matrix by the fade value at the path ends and returns that value.
 * Evidence: The points are read from the path record (points at 4, count at
 *   0x14), func_123C70 sets the matrix to identity, func_125FE0 multiplies a
 *   vector by the matrix, func_017028 returns the fade from the position and
 *   the length, and the sway angles go through fmodf with two pi and sinf. The
 *   purpose of the skipped store when func_0BBD30 is true (likely a pause
 *   test) is an assumption.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x177D50; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x177D50 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec3 x;
    Vec3 y;
    Vec3 z;
    Vec3 t;
} Matrix;

typedef struct {
    int field_00;
    Vec4 *points;
    unsigned char pad_08[0xC];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
    int field_04;
    float fade;
    unsigned char loop;
    unsigned char field_0D;
    unsigned char field_0E;
    unsigned char smoothing;
    int pad_10[2];
    Vec3 sway;
    Vec3 sway_speed;
    int field_30;
    float scale;
} Parameters;

typedef struct {
    unsigned char pad_00[0x54];
    Parameters *parameters;
    unsigned char pad_58[0x18];
    float time;
} Actor;

typedef struct {
    Actor *actor;
    int field_04;
    float offset_x;
    float offset_y;
    float progress;
    unsigned char random_speed[3];
    unsigned char random_phase[3];
    unsigned char random_size[2];
    Vec3 position;
} Follower;

extern Vec3 D_00217E88;

extern float sqrtf(float x);
extern float sinf(float x);
extern float fmodf(float x, float y);
extern void func_123C70(void *matrix);
extern int func_1EB278(float x);
extern int func_0BBD30(void);
extern void func_125FE0(Vec3 *out, const Matrix *matrix, const Vec3 *a);
extern void func_017028(float *out, float position, float length);
extern void func_128CB0(Matrix *out, const Matrix *matrix, int flags, float x, float y, float z);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *out, float s, const Vec3 *a)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static inline void Accumulate(Vec3 *out, const Vec3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static inline void ScaleBy(Vec3 *out, float s)
{
    out->x *= s;
    out->y *= s;
    out->z *= s;
}

static inline void Multiply(Vec3 *out, const Vec3 *a)
{
    out->x *= a->x;
    out->y *= a->y;
    out->z *= a->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, float s)
{
    out->x += a->x * s;
    out->y += a->y * s;
    out->z += a->z * s;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float length_sq = Dot(v, v);
    float inverse;

    if (length_sq < 2.3841857910156e-07f)
        return;
    inverse = 1.0f / Sqrt(length_sq);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static inline float ByteToRange(unsigned char value, float low, float high)
{
    return value * ((high - low) / 255.0f) + low;
}

static inline void ToRadians(Vec3 *out, const Vec3 *a)
{
    out->x = a->x * 3.1415927f / 180.0f;
    out->y = a->y * 3.1415927f / 180.0f;
    out->z = a->z * 3.1415927f / 180.0f;
}

static inline float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    else if (angle >= 3.1415927f)
        angle -= 6.2831855f;
    return angle;
}

static inline const float *GetFade(const Parameters *parameters)
{
    return &parameters->fade;
}

float func_177D50(Follower *follower, Matrix *out, int snap)
{
    Actor *actor = follower->actor;
    Parameters *p = actor->parameters;
    Path *path = p->path;
    int index;
    int previous;
    int next;
    float progress;
    float fraction;
    Vec3 sway;
    Vec3 from;
    Vec3 to;
    Vec3 position;
    Vec3 local;
    float scale;

    func_123C70(out);
    progress = follower->progress;
    index = func_1EB278(progress);
    previous = index - 1;
    next = index + 1;
    fraction = fmodf(progress, 1.0f);
    if (previous < 0 && p->loop == 0)
        Copy(&follower->position, (Vec3 *)&path->points[index]);
    if (next >= path->count) {
        if (p->loop == 0) {
            next = index;
            Copy(&follower->position, (Vec3 *)&path->points[next]);
        } else {
            next -= path->count;
        }
    }
    Scale(&from, 1.0f - fraction, (Vec3 *)&path->points[index]);
    Scale(&to, fraction, (Vec3 *)&path->points[next]);
    Add(&position, &to, &from);
    if (!snap) {
        ScaleBy(&position, 1.0f - p->smoothing / 100.0f);
        AddScaled(&position, &follower->position, p->smoothing / 100.0f);
    }
    Sub(&out->z, &position, &follower->position);
    Normalize(&out->z);
    if (!func_0BBD30())
        Copy(&follower->position, &position);
    Cross(&out->x, &D_00217E88, &out->z);
    Normalize(&out->x);
    Cross(&out->y, &out->z, &out->x);
    Copy(&out->t, &position);
    if ((p->sway.x != 0.0f || p->sway.y != 0.0f || p->sway.z != 0.0f)
        && (p->sway_speed.x != 0.0f || p->sway_speed.y != 0.0f || p->sway_speed.z != 0.0f)) {
        Vec3 speed;
        Vec3 phase;
        Vec3 rate;

        Set(&local, ByteToRange(follower->random_size[0], 0.0f, 1.0f), 1.0f, ByteToRange(follower->random_size[1], 0.0f, 1.0f));
        Set(&speed, ByteToRange(follower->random_speed[0], 0.7f, 1.0f), ByteToRange(follower->random_speed[1], 0.7f, 1.0f), ByteToRange(follower->random_speed[2], 0.7f, 1.0f));
        Set(&phase, ByteToRange(follower->random_phase[0], -3.1415927f, 3.1415927f), ByteToRange(follower->random_phase[1], -3.1415927f, 3.1415927f), ByteToRange(follower->random_phase[2], -3.1415927f, 3.1415927f));
        ToRadians(&rate, &p->sway_speed);
        Multiply(&speed, &rate);
        ScaleBy(&speed, actor->time * 0.033333335f);
        Accumulate(&phase, &speed);
        phase.x = WrapAngle(phase.x);
        phase.y = WrapAngle(phase.y);
        phase.z = WrapAngle(phase.z);
        sway.x = sinf(phase.x);
        sway.y = sinf(phase.y);
        sway.z = sinf(phase.z);
        Multiply(&sway, &local);
    } else {
        Set(&sway, 0.0f, 0.0f, 0.0f);
    }
    local.y = follower->offset_y + sway.y;
    local.x = follower->offset_x + sway.x;
    local.z = sway.z;
    func_125FE0(&out->t, out, &local);
    scale = 1.0f;
    func_017028(&scale, follower->progress / path->count, *GetFade(p));
    func_128CB0(out, out, 0, scale * p->scale * 3.0517578e-05f, scale * p->scale * 3.0517578e-05f, scale * p->scale * 3.0517578e-05f);
    return scale;
}
