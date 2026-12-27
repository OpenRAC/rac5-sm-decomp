/* RAC5 role
 * Symbol: func_0657A0
 * Name: UpdateRibbon
 * Kind: descriptive
 * Subsystem: Effects / Ribbon
 * Confidence: high
 * Behavior: While enabled it starts the ribbon if needed, advances its phase
 *   and scroll values, stores the source point and moves a second point toward
 *   the goal with a damped, clamped spring. Every second call it appends the
 *   source to a ring of twelve points, dropping the first one when the ring is
 *   full. When disabled it records one last point and marks the ribbon
 *   inactive. In both cases it steps the oldest index back by one and corrects
 *   it to the number of recorded points.
 * Evidence: func_065428 resets the record, func_065728 fills one 36-byte
 *   ring entry from the source and the spring point, and D_001DFE00 holds the
 *   three spring settings. The use of the oldest index by the drawing code is
 *   not shown here.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0658C8
 */

/* LEVEL_24.REL:0x0658C8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char data[0x24];
} RibbonPoint;

typedef struct {
    RibbonPoint points[12];
    Vec3 source;
    float position[3];
    float speed[3];
    char pad_1D4[0x24];
    float phase;
    float scroll;
    unsigned char active;
    unsigned char changed;
    unsigned char pad_202;
    unsigned char oldest;
    unsigned char newest;
    unsigned char first;
    unsigned char count;
    unsigned char wait;
} Ribbon;

extern float D_001BFF1C[1];
extern float D_001DFE00[3];

extern void func_065428(Ribbon *ribbon);
extern void func_065728(Ribbon *ribbon, RibbonPoint *point, const Vec3 *source);

static __inline__ const int *MinRef(const int *x, const int *y)
{
    return *x < *y ? x : y;
}

static __inline__ int Min(int a, int b)
{
    return *MinRef(&a, &b);
}

static __inline__ void Spring(float *value, float target, float *speed, float stiffness, float damping, float max_speed)
{
    int steps = Min((int)(D_001BFF1C[0] * 59.998802f), 2);
    int i;
    float next;

    for (i = 0; i < steps; i++) {
        next = (target - *value) * stiffness - *speed * damping;
        *speed = next;
        if (next > max_speed)
            *speed = max_speed;
        else if (next < -max_speed)
            *speed = -max_speed;
        *value += *speed;
    }
}

static __inline__ void SpringVector(float *value, const float *target, float *speed, const float *setting)
{
    Spring(&value[0], target[0], &speed[0], setting[0], setting[1], setting[2]);
    Spring(&value[1], target[1], &speed[1], setting[0], setting[1], setting[2]);
    Spring(&value[2], target[2], &speed[2], setting[0], setting[1], setting[2]);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddPoint(Ribbon *ribbon, const Vec3 *source)
{
    if (ribbon->count == 12) {
        ribbon->newest = ribbon->first;
        ribbon->first = (ribbon->first + 1) % 12;
    } else {
        ribbon->count++;
        ribbon->newest = (ribbon->newest + 1) % 12;
    }
    func_065728(ribbon, &ribbon->points[ribbon->newest], source);
}

static __inline__ unsigned char Previous(int index, int size)
{
    return (index + size - 1) % size;
}

void func_0657A0(Ribbon *ribbon, const Vec3 *source, const float *goal, int enabled)
{
    ribbon->changed = 0;
    if (enabled) {
        if (!ribbon->active) {
            func_065428(ribbon);
            ribbon->active = 1;
        }
        ribbon->phase += (0.009765625f * STEP);
        if (ribbon->phase > 1.0f)
            ribbon->phase -= 1.0f;
        ribbon->scroll += (0.04882813f * STEP);
        Copy(&ribbon->source, source);
        SpringVector(ribbon->position, goal, ribbon->speed, D_001DFE00);
        if (ribbon->wait == 0) {
            AddPoint(ribbon, source);
            ribbon->wait = 1;
        }
        ribbon->wait--;
    } else if (ribbon->active) {
        func_065728(ribbon, &ribbon->points[ribbon->newest], source);
        ribbon->active = 0;
    }
    ribbon->oldest = Previous(ribbon->oldest, 12);
    if (ribbon->count < 2)
        ribbon->oldest = 0xFF;
    else if (ribbon->oldest >= ribbon->count)
        ribbon->oldest = ribbon->newest;
}
