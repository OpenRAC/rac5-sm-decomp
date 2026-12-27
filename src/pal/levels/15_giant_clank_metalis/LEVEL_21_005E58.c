/* RAC5 role
 * Symbol: func_005E58
 * Name: UpdateCameraObstruction
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Shortens the camera distance when something blocks the view. It
 *   places the line of sight for the current distance and again for the
 *   maximum distance, probes along that line with func_005888 and, when the
 *   hit is nearer than the full line, marks the input as blocked. When the hit
 *   is also nearer than the wanted length, the end point is moved back to it,
 *   at most by a small slack per call and never below the minimum distance,
 *   and the new distance is written, clamped between the minimum and maximum
 *   of the camera.
 * Evidence: func_002120 and func_0056F0 build the camera point and the line
 *   from yaw, pitch and distance, and func_005888 returns the free length of a
 *   line. The limits are read from the camera record in D_00143EBC. The
 *   meaning of the two flag bits that choose the slack is unknown.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x005E58
 */

/* LEVEL_21.REL:0x005E58 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Input {
    char pad_00[8];
    float yaw;
    float pitch;
    float distance;
    char pad_14[4];
    unsigned char blocked;
} Input;

typedef struct Camera {
    char pad_00[0x40];
    unsigned long flags;
    char pad_48[0x88];
    float maxDistance;
    char pad_D4[0x1BC];
    float nearRadius;
    float farRadius;
    char pad_298[0x1C];
    float minDistance;
} Camera;

extern Camera *D_00143EBC;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_002120(Vec3 *eye, Vec3 *direction, Vec3 *target, float yaw, float pitch, float distance);
extern void func_0056F0(Vec3 *start, Vec3 *end, Vec3 *target, Vec3 *eye, Vec3 *direction, float scale);
extern void func_005620(Vec3 *out, Vec3 *in, Vec3 *direction, float scale);
extern float func_005888(Vec3 *start, Vec3 *direction, float length, float offset, float nearRadius, float farRadius);

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScale(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float LengthOf(const Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(squared);
}

static __inline__ float Distance(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    float squared = dx * dx + dy * dy + dz * dz;

    return sqrtf(squared);
}

static __inline__ void Scale(Vec3 *v, float s)
{
    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ float Clamp(float value, float low, float high)
{
    float twice = high + high;
    float sum = value + low + fabsf(low - value);

    return (sum + twice - fabsf(twice - sum)) * 0.25f;
}

static __inline__ float ScaleAt(float distance)
{
    float part;
    float ratio;

    part = distance / D_00143EBC->maxDistance;
    ratio = D_00143EBC->nearRadius / D_00143EBC->farRadius;

    return ratio + (1.0f - ratio) * part;
}

void func_005E58(Input *input, Vec3 *target)
{
    Vec4 eye;
    Vec4 direction;
    Vec4 start;
    Vec4 end;
    Vec4 line;
    Vec4 farEye;
    Vec4 farDirection;
    Vec4 farStart;
    Vec4 farEnd;
    Vec4 moved;
    float scale;
    float farScale;
    float length;
    float farLength;
    float wanted;
    float slack;
    float back;
    float hit;
    float nearRadius;
    float farRadius;

    scale = ScaleAt(input->distance);
    func_002120((Vec3 *)&eye, (Vec3 *)&direction, target, input->yaw, input->pitch, input->distance);
    func_0056F0((Vec3 *)&start, (Vec3 *)&end, target, (Vec3 *)&eye, (Vec3 *)&direction, scale);
    Sub((Vec3 *)&line, (Vec3 *)&end, (Vec3 *)&start);
    length = LengthOf((Vec3 *)&line);
    Scale((Vec3 *)&line, 1.0f / length);
    wanted = Max(length, D_00143EBC->minDistance);
    farScale = ScaleAt(D_00143EBC->maxDistance);
    func_002120((Vec3 *)&farEye, (Vec3 *)&farDirection, target, input->yaw, input->pitch, D_00143EBC->maxDistance);
    func_0056F0((Vec3 *)&farStart, (Vec3 *)&farEnd, target, (Vec3 *)&farEye, (Vec3 *)&farDirection, farScale);
    farLength = Distance((Vec3 *)&farEnd, (Vec3 *)&farStart);
    nearRadius = D_00143EBC->nearRadius * 1.03f;
    farRadius = scale * D_00143EBC->farRadius * 1.03f;
    if (!((unsigned char)(D_00143EBC->flags >> 2) & 1) || ((unsigned char)(D_00143EBC->flags >> 6) & 1)) {
        slack = STEP;
        back = 1.8f;
    } else {
        slack = 0.9f;
        back = slack;
    }
    hit = func_005888((Vec3 *)&start, (Vec3 *)&line, farLength,
                      Clamp(wanted - back, D_00143EBC->minDistance, farLength) - 0.1f, nearRadius, farRadius);
    if (hit < farLength) {
        input->blocked = 1;
        if (hit < wanted) {
            if (wanted - hit > slack)
                hit = wanted - slack;
            if (hit < D_00143EBC->minDistance)
                hit = D_00143EBC->minDistance;
            AddScale((Vec3 *)&end, (Vec3 *)&start, (Vec3 *)&line, hit);
            Sub((Vec3 *)&moved, (Vec3 *)&end, target);
            func_005620((Vec3 *)&moved, (Vec3 *)&moved, (Vec3 *)&direction, scale);
            input->distance = Clamp(Length((Vec3 *)&moved), D_00143EBC->minDistance, D_00143EBC->maxDistance);
        }
    }
}
