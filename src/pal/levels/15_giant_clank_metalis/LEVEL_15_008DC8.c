/* RAC5 role
 * Symbol: func_008DC8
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
 * Evidence: func_007E88 is the exact blend start of two poses, func_0080B0
 *   returns the remaining length and func_008708 the new ring index, which is
 *   masked with 0x7F; the active record comes from D_00143EBC. The meaning of
 *   the two scalar pose values is not established.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x008DD0
 */

/* LEVEL_15.REL:0x008DD0 */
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

extern CameraRef D_00143EBC;
extern float D_00173CF0[4];

extern float fabsf(float x);
extern void func_007E88(Blend *s, PoseData *a, PoseData *b, float speed);
extern float func_0080B0(Blend *s, PoseData *ring, int first, int count, float speed);
extern int func_008708(PoseData *out, Blend *s, PoseData *ring, int first, int count, float distance, float speed);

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

void func_008DC8(void)
{
    PoseData last;
    float speed;
    float length;
    float excess;
    float gain;
    float distance;
    int first;

    if (D_00143EBC.active->count < 2) {
        D_00143EBC.active->pose = *(D_00143EBC.active->ring + D_00143EBC.active->first);
        D_00143EBC.active->change.p.x = 0.0f;
        D_00143EBC.active->change.p.y = 0.0f;
        D_00143EBC.active->change.p.z = 0.0f;
        D_00143EBC.active->change.yaw = 0.0f;
        D_00143EBC.active->change.s0 = 0.0f;
        D_00143EBC.active->change.s1 = 0.0f;
        return;
    }
    last = D_00143EBC.active->pose;
    speed = 1.0f / (D_00143EBC.active->rate * (0.09749794f * STEP));
    if (GetFlag(D_00143EBC.active->flags, 7)) {
        func_007E88(&D_00143EBC.active->blend, &D_00143EBC.active->ring[D_00143EBC.active->first],
                    &D_00143EBC.active->ring[(D_00143EBC.active->first + 1) & 0x7F], speed);
        Restart(&D_00143EBC.active->filter);
    }
    length = func_0080B0(&D_00143EBC.active->blend, D_00143EBC.active->ring, D_00143EBC.active->first,
                         D_00143EBC.active->count, speed);
    D_00143EBC.active->filter.value = length;
    Transform(&D_00143EBC.active->filter.value, &D_00143EBC.active->filter.speed, D_00173CF0[0],
              D_00173CF0[1], D_00173CF0[2], D_00173CF0[3]);
    if (D_00143EBC.active->filter.value < 0.0f) {
        Restart(&D_00143EBC.active->filter);
    }
    if (length > 0.0f) {
        excess = length - 0.0f;
        gain = excess * 0.01f + 1.0f;
        distance = (length - D_00143EBC.active->filter.value) * gain;
        distance = Min(distance, excess);
    } else {
        distance = length - D_00143EBC.active->filter.value;
    }
    distance = Max(distance, 0.01f);
    first = func_008708(&D_00143EBC.active->pose, &D_00143EBC.active->blend, D_00143EBC.active->ring,
                        D_00143EBC.active->first, D_00143EBC.active->count, distance, speed);
    D_00143EBC.active->count -= first - D_00143EBC.active->first;
    D_00143EBC.active->first = first & 0x7F;
    SetFlag(&D_00143EBC.active->flags, 7, D_00143EBC.active->count < 2);
    D_00143EBC.active->change.p.x = D_00143EBC.active->pose.pose.p.x - last.pose.p.x;
    D_00143EBC.active->change.p.y = D_00143EBC.active->pose.pose.p.y - last.pose.p.y;
    D_00143EBC.active->change.p.z = D_00143EBC.active->pose.pose.p.z - last.pose.p.z;
    D_00143EBC.active->change.yaw = D_00143EBC.active->pose.pose.yaw - last.pose.yaw;
    D_00143EBC.active->change.s0 = D_00143EBC.active->pose.pose.s0 - last.pose.s0;
    D_00143EBC.active->change.s1 = D_00143EBC.active->pose.pose.s1 - last.pose.s1;
}
