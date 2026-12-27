/* RAC5 role
 * Symbol: func_009078
 * Name: AdvancePoseRing
 * Kind: descriptive
 * Subsystem: Camera / Pose playback
 * Confidence: medium
 * Behavior: Moves the active camera pose along its ring of 128 recorded
 *   poses. With fewer than two poses it copies the first one and clears the
 *   change values. Otherwise it starts a new blend when flag bit 7 is set,
 *   filters the measured length with a 2 by 2 matrix, derives a step distance
 *   of at least 0.01, advances the ring and stores the change of position, yaw
 *   and two scalar values since the last call.
 * Evidence: func_008138 is the exact blend start of two poses, func_008360
 *   returns the remaining length and func_0089B8 the new ring index, which is
 *   masked with 0x7F; the active record comes from D_001BFED4. The meaning of
 *   the two scalar pose values is not established.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0090B0
 */

/* LEVEL_24.REL:0x0090B0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float q[4];
    Vec3 p;
    float yaw;
    float s0;
    float s1;
    float pad[2];
} Pose;

typedef union {
    Pose pose;
    u128 quad[3];
} PoseData;

typedef struct {
    Vec3 from;
    Vec3 to;
    char pad_18[8];
    PoseData start;
    PoseData cur;
    Vec3 prev;
    Vec3 next;
    Vec3 step;
    float lenA4;
    float lenA8;
    int index;
    float rate;
    int count;
} Blend;

typedef struct {
    float value;
    float speed;
    float target;
} Filter;

typedef struct {
    Vec3 p;
    float yaw;
    float s0;
    float s1;
} Change;

typedef struct {
    char pad_00[0x40];
    unsigned long flags;
    char pad_48[0x88];
    float rate;
    char pad_D4[0x380 - 0xD4];
    PoseData pose;
    char pad_3B0[0x10];
    Change change;
    char pad_3D8[8];
    Blend blend;
    Filter filter;
    char pad_4AC[4];
    PoseData ring[128];
    int first;
    int count;
} Camera;

typedef struct {
    Camera *active;
} CameraRef;

extern CameraRef D_001BFED4;
extern float D_001F7A70[4];

extern float fabsf(float x);
extern void func_008138(Blend *s, PoseData *a, PoseData *b, float speed);
extern float func_008360(Blend *s, PoseData *ring, int first, int count, float speed);
extern int func_0089B8(PoseData *out, Blend *s, PoseData *ring, int first, int count, float distance, float speed);

static __inline__ void Restart(Filter *f)
{
    f->value = f->target;
    f->speed = 0.0f;
}

static __inline__ unsigned char GetFlag(unsigned long flags, int bit)
{
    return (unsigned char)(flags >> bit) & 1;
}

static __inline__ void SetFlag(unsigned long *flags, int bit, long value)
{
    *flags = (*flags & ~(1L << bit)) | (value << bit);
}

static __inline__ void Transform(float *px, float *py, float xx, float xy, float yx, float yy)
{
    float x;
    float y;

    x = xx * *px + xy * *py;
    y = yx * *px + yy * *py;
    *px = x;
    *py = y;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

void func_009078(void)
{
    PoseData last;
    float speed;
    float length;
    float excess;
    float gain;
    float distance;
    int first;

    if (D_001BFED4.active->count < 2) {
        D_001BFED4.active->pose = *(D_001BFED4.active->ring + D_001BFED4.active->first);
        D_001BFED4.active->change.p.x = 0.0f;
        D_001BFED4.active->change.p.y = 0.0f;
        D_001BFED4.active->change.p.z = 0.0f;
        D_001BFED4.active->change.yaw = 0.0f;
        D_001BFED4.active->change.s0 = 0.0f;
        D_001BFED4.active->change.s1 = 0.0f;
        return;
    }
    last = D_001BFED4.active->pose;
    speed = 1.0f / (D_001BFED4.active->rate * (0.09749794f * STEP));
    if (GetFlag(D_001BFED4.active->flags, 7)) {
        func_008138(&D_001BFED4.active->blend, &D_001BFED4.active->ring[D_001BFED4.active->first],
                    &D_001BFED4.active->ring[(D_001BFED4.active->first + 1) & 0x7F], speed);
        Restart(&D_001BFED4.active->filter);
    }
    length = func_008360(&D_001BFED4.active->blend, D_001BFED4.active->ring, D_001BFED4.active->first,
                         D_001BFED4.active->count, speed);
    D_001BFED4.active->filter.value = length;
    Transform(&D_001BFED4.active->filter.value, &D_001BFED4.active->filter.speed, D_001F7A70[0],
              D_001F7A70[1], D_001F7A70[2], D_001F7A70[3]);
    if (D_001BFED4.active->filter.value < 0.0f) {
        Restart(&D_001BFED4.active->filter);
    }
    if (length > 0.0f) {
        excess = length - 0.0f;
        gain = excess * 0.01f + 1.0f;
        distance = (length - D_001BFED4.active->filter.value) * gain;
        distance = Min(distance, excess);
    } else {
        distance = length - D_001BFED4.active->filter.value;
    }
    distance = Max(distance, 0.01f);
    first = func_0089B8(&D_001BFED4.active->pose, &D_001BFED4.active->blend, D_001BFED4.active->ring,
                        D_001BFED4.active->first, D_001BFED4.active->count, distance, speed);
    D_001BFED4.active->count -= first - D_001BFED4.active->first;
    D_001BFED4.active->first = first & 0x7F;
    SetFlag(&D_001BFED4.active->flags, 7, D_001BFED4.active->count < 2);
    D_001BFED4.active->change.p.x = D_001BFED4.active->pose.pose.p.x - last.pose.p.x;
    D_001BFED4.active->change.p.y = D_001BFED4.active->pose.pose.p.y - last.pose.p.y;
    D_001BFED4.active->change.p.z = D_001BFED4.active->pose.pose.p.z - last.pose.p.z;
    D_001BFED4.active->change.yaw = D_001BFED4.active->pose.pose.yaw - last.pose.yaw;
    D_001BFED4.active->change.s0 = D_001BFED4.active->pose.pose.s0 - last.pose.s0;
    D_001BFED4.active->change.s1 = D_001BFED4.active->pose.pose.s1 - last.pose.s1;
}
