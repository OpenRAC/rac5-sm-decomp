/* RAC5 role
 * Symbol: func_0062F0
 * Name: CollideCamera
 * Kind: descriptive
 * Subsystem: Camera / Collision
 * Confidence: high
 * Behavior: Keeps the camera out of walls. It shortens the distance to the
 *   target when something is in the way, asks the collision query for a
 *   corrected eye position, turns that position into a new yaw and pitch, and
 *   stops the turning speeds that work against the correction. It then
 *   measures how far the camera can go back along the line of sight, moves the
 *   distance toward that value by a limited step and stores it. While the
 *   camera flag for repeated tests is set and something is hit, this is
 *   repeated up to sixteen times.
 * Evidence: LEVEL_01_0071A8 calls it with the wanted yaw, pitch and distance
 *   and damps the result. func_005E58 shortens the distance, func_002120 gives
 *   the eye and direction for an angle pair, func_001978 is the inverse,
 *   func_0056F0 builds the start and end of the test, func_00CE60 is the
 *   collision query and func_005960 the test backward. The meaning of the flag
 *   bits 1 and 9 of the camera is inferred from their use here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0062F0, LEVEL_21.REL + 0x0062F0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0062F0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Input {
    float side;
    float height;
    float yaw;
    float pitch;
    float distance;
    float timer;
    unsigned char blocked;
} Input;

typedef struct Query {
    Vec3 target;
    Vec3 start;
    Vec3 end;
    float nearRadius;
    float farRadius;
    Vec3 normal;
    float side;
    float height;
    Vec3 up;
    Vec3 right;
    float sideLimit;
    float heightLimit;
    float value_60;
    Vec3 motion;
} Query;

typedef struct Camera {
    char pad_00[0x40];
    unsigned long flags;
    char pad_48[0xC];
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    float radius;
    char pad_7C[0x10];
    float height;
    char pad_90[0x40];
    float maxDistance;
    char pad_D4[0xC];
    float pitchSpeed;
    float yawSpeed;
    char pad_E8[0x68];
    float yawDrift;
    char pad_154[0x18];
    Vec3 target;
    char pad_178[0x50];
    Vec3 axis;
    char pad_1D4[0xBC];
    float nearRadius;
    float farRadius;
    float forwardOffset;
    float upOffset;
    float sideLimit;
    float heightLimit;
    float value_2A8;
    char pad_2AC[8];
    float minDistance;
    float longDistance;
    float maxStep;
    char pad_2C0[8];
    int state;
    char pad_2CC[0x9C];
    Vec3 motion;
} Camera;

extern Camera *D_00143EBC[1];

extern float sqrtf(float x);
extern float fabsf(float x);
extern float floorf(float x);
extern void func_001978(const Vec3 *eye, const Vec3 *axes, const Vec3 *target, float *yaw, float *pitch, float radius, float height);
extern void func_002120(Vec3 *eye, Vec3 *direction, const Vec3 *target, float yaw, float pitch, float distance);
extern void func_005620(Vec3 *out, const Vec3 *in, const Vec3 *direction, float scale);
extern void func_0056F0(Vec3 *start, Vec3 *end, const Vec3 *target, const Vec3 *eye, const Vec3 *direction, float scale);
extern float func_005960(float length, float back, float radius, float margin, const Vec3 *start, const Vec3 *direction);
extern unsigned char func_005A28(void);
extern void func_005E58(Input *input, Vec3 *target);
extern int func_00CE60(Query *query, int include, int exclude);

static __inline__ Camera *GetCamera(void)
{
    return D_00143EBC[0];
}

static __inline__ unsigned char GetFlag(unsigned long flags, int bit)
{
    return (unsigned char)(flags >> bit) & 1;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float s)
{
    out->x = s * in->x;
    out->y = s * in->y;
    out->z = s * in->z;
}

static __inline__ void Cross(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const Vec3 *v)
{
    float squared = Dot(v, v);

    return sqrtf(squared);
}

static __inline__ float LengthOf(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(Vec3 *v)
{
    Scale(v, v, 1.0f / Length(v));
}

static __inline__ float TakeLength(Vec3 *v)
{
    float length = Length(v);

    Scale(v, v, 1.0f / length);
    return length;
}

static __inline__ void NormalizeSafe(Vec3 *out, const Vec3 *in)
{
    float squared = Dot(in, in);

    if (squared < 2.384185791015625e-07f)
        return;
    squared = sqrtf(squared);
    Scale(out, in, 1.0f / squared);
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ const float *Smaller(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float NoMoreThanZero(float a)
{
    return (a - fabsf(a)) * 0.5f;
}

static __inline__ float NoLessThanZero(float a)
{
    return (a + fabsf(a)) * 0.5f;
}

static __inline__ float Clamp(float value, float low, float high)
{
    float twice = high + high;
    float sum = value + low + fabsf(low - value);

    return (sum + twice - fabsf(twice - sum)) * 0.25f;
}

static __inline__ float Wrap(float angle)
{
    return angle - floorf(angle * 0.15915493667125702f + 0.5f) * 6.2831854820251465f;
}

int func_0062F0(Input *input)
{
    Vec4 target;
    Query query;
    Vec4 eye;
    Vec4 direction;
    Vec4 end;
    Vec4 delta;
    Vec4 moved;
    float yaw;
    float pitch;
    float reach;
    float limit;
    int tries;
    int skip;
    int hit;

    if (!func_005A28()) {
        input->distance = GetCamera()->maxDistance;
        return 1;
    }
    AddScaled((Vec3 *)&target, &GetCamera()->target, &GetCamera()->up, 0.3f);
    skip = GetFlag(GetCamera()->flags, 1) ^ 1;
    tries = 0;
    do {
        float maxDistance;
        float part;
        float ratio;
        float radius;
        float height;
        float scale;
        float length;
        float distance;

        func_005E58(input, (Vec3 *)&target);
        maxDistance = GetCamera()->maxDistance;
        part = input->distance / maxDistance;
        radius = GetCamera()->radius * part;
        height = (GetCamera()->height - 0.3f) * part;
        ratio = GetCamera()->nearRadius / GetCamera()->farRadius;
        scale = ratio + (1.0f - ratio) * part;
        func_002120((Vec3 *)&eye, (Vec3 *)&direction, (Vec3 *)&target, input->yaw, input->pitch, input->distance);
        func_0056F0(&query.start, (Vec3 *)&end, (Vec3 *)&target, (Vec3 *)&eye, (Vec3 *)&direction, scale);
        query.target = *(Vec3 *)&target;
        query.end = *(Vec3 *)&end;
        query.nearRadius = GetCamera()->nearRadius;
        query.farRadius = scale * GetCamera()->farRadius;
        query.side = input->side;
        query.height = input->height;
        query.up = GetCamera()->up;
        query.sideLimit = GetCamera()->sideLimit - 0.3f;
        query.heightLimit = GetCamera()->heightLimit - 0.3f;
        query.value_60 = GetCamera()->value_2A8;
        Cross(&query.right, &GetCamera()->up, (Vec3 *)&direction);
        Normalize(&query.right);
        query.motion = GetCamera()->motion;
        hit = !skip && func_00CE60(&query, 0x1020, 0);
        *(Vec3 *)&end = query.end;
        input->side = query.side;
        input->height = query.height;
        if (!hit) {
            if (input->distance == maxDistance) {
                if (!skip)
                    break;
            }
        } else {
            float step;
            float turn;

            AddScaled((Vec3 *)&eye, (Vec3 *)&end, &GetCamera()->up, GetCamera()->upOffset);
            Subtract((Vec3 *)&delta, (Vec3 *)&eye, (Vec3 *)&target);
            NormalizeSafe((Vec3 *)&direction, (Vec3 *)&delta);
            AddScaled((Vec3 *)&eye, (Vec3 *)&eye, (Vec3 *)&direction, GetCamera()->forwardOffset);
            func_001978((Vec3 *)&eye, &GetCamera()->right, (Vec3 *)&target, &yaw, &pitch, radius, height);
            step = Wrap(yaw - input->yaw);
            if (step < 0.0f) {
                if (GetCamera()->yawDrift > 0.0f)
                    GetCamera()->yawDrift = NoLessThanZero(GetCamera()->yawDrift + step);
                if (GetCamera()->yawSpeed > 0.0f)
                    GetCamera()->yawSpeed = NoLessThanZero(GetCamera()->yawSpeed + step);
            } else if (step > 0.0f) {
                if (GetCamera()->yawDrift < 0.0f)
                    GetCamera()->yawDrift = NoMoreThanZero(GetCamera()->yawDrift + step);
                if (GetCamera()->yawSpeed < 0.0f)
                    GetCamera()->yawSpeed = NoMoreThanZero(GetCamera()->yawSpeed + step);
            }
            input->yaw = yaw;
            if (fabsf(input->pitch - pitch) < 0.01745329238474369f) {
                func_002120((Vec3 *)&eye, (Vec3 *)&direction, (Vec3 *)&target, input->yaw, input->pitch, input->distance);
                func_0056F0(&query.start, (Vec3 *)&end, (Vec3 *)&target, (Vec3 *)&eye, (Vec3 *)&direction, scale);
            } else {
                turn = pitch - input->pitch;
                if (turn < 0.0f && GetCamera()->pitchSpeed > 0.0f)
                    GetCamera()->pitchSpeed = NoLessThanZero(GetCamera()->pitchSpeed + turn);
                else if (turn > 0.0f && GetCamera()->pitchSpeed < 0.0f)
                    GetCamera()->pitchSpeed = NoMoreThanZero(GetCamera()->pitchSpeed + turn);
                input->pitch = pitch;
            }
        }
        Subtract((Vec3 *)&delta, (Vec3 *)&end, &query.start);
        length = TakeLength((Vec3 *)&delta);
        {
            float farthest = GetCamera()->maxDistance;
            float wide = GetCamera()->farRadius * 0.9f;
            float back = GetCamera()->minDistance - 0.1f;
            float room = func_005960(farthest, back, wide, 0.1f, &query.start, (Vec3 *)&delta);

            limit = room;
        }
        if (limit < length) {
            distance = length - Min(length - limit, GetCamera()->maxStep);
            input->blocked = 1;
        } else {
            reach = length + fabsf(Dot(&GetCamera()->axis, (Vec3 *)&delta));
            distance = *Smaller(&reach, &limit);
            length = distance;
        }
        if (!(distance < GetCamera()->longDistance))
            GetCamera()->state = 5;
        distance = Max(distance, GetCamera()->minDistance);
        if (limit < length)
            input->timer = 0.0f;
        AddScaled((Vec3 *)&end, &query.start, (Vec3 *)&delta, distance);
        Subtract((Vec3 *)&moved, (Vec3 *)&end, (Vec3 *)&target);
        func_005620((Vec3 *)&moved, (Vec3 *)&moved, (Vec3 *)&direction, scale);
        input->distance = Clamp(LengthOf((Vec3 *)&moved), GetCamera()->minDistance, maxDistance);
        if (!GetFlag(GetCamera()->flags, 9) || !hit)
            break;
        skip = GetFlag(GetCamera()->flags, 1) ^ 1;
    } while (++tries < 16);
    return 1;
}
