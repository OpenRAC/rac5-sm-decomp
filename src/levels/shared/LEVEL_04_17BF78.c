/* RAC5 role
 * Symbol: func_17BF78
 * Name: ApplySlideStep
 * Kind: inferred
 * Subsystem: Objects / Sliding motion
 * Confidence: medium
 * Behavior: Motion callback for a planar step. A nonzero last argument only
 *   ends mode 4; otherwise, unless the mode is 3, a negative progress sets
 *   mode 0 with a countdown of 30 and copies one sample number, and any other
 *   progress sets mode 1 with a timer of 15. The part of the step along the
 *   object axis is added to the progress. The part across the axis is added to
 *   the drift vector scaled by its speed, and the result is stored as unit
 *   direction and speed.
 * Evidence: The setup at LEVEL_04:0x17C268 stores this address with three
 *   other motion callbacks in one table. The vector work is plain: projection
 *   on the axis at +0x20, removal of that part and normalization with a lower
 *   limit. What the modes stand for is not established, and the second and
 *   fourth arguments are not read.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17BF78, LEVEL_08.REL + 0x187668; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_04.REL:0x17BF78 */
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float progress;
    char pad_04[8];
    float speed;
    Vec2 drift;
    char pad_18[0x108 - 0x18];
    unsigned int sample;
    unsigned int previousSample;
    char pad_110[8];
    unsigned short countdown;
} Motion;

typedef struct {
    char pad_00[0x20];
    Vec3 axis;
    char pad_2C[0x45 - 0x2C];
    unsigned char mode;
    char pad_46[0x58 - 0x46];
    Motion *motion;
    char pad_5C[0x70 - 0x5C];
    float timer;
} Object;

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Dot(const Vec3 *a, const Vec2 *b)
{
    return a->x * b->x + a->z * b->y;
}

static __inline__ void AddAxis(Vec2 *out, const Vec2 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->z * k;
}

static __inline__ void AddScaled(Vec2 *out, const Vec2 *a, const Vec2 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
}

static __inline__ float Normalize(Vec2 *v)
{
    float square = v->x * v->x + v->y * v->y;
    float one = 1.0f;
    float length;

    if (square < 0.00000023841858f)
        return 0.0f;
    length = Sqrt(square);
    square = one / length;
    v->x = square * v->x;
    v->y = square * v->y;
    return length;
}

static __inline__ void Drift(Vec2 *dir, float *speed, const Vec2 *add)
{
    AddScaled(dir, add, dir, *speed);
    *speed = Normalize(dir);
}

void func_17BF78(Object *o, void *unused, Vec2 *step, float *result, int alternate)
{
    Motion *motion = o->motion;
    float along;
    Vec2 across;

    if (alternate && o->mode == 4) {
        o->mode = 0;
    } else if (o->mode != 3 && !alternate) {
        if (motion->progress < 0.0f) {
            o->mode = 0;
            motion->countdown = 30;
            motion->previousSample = motion->sample;
        } else {
            o->mode = 1;
            o->timer = 15.0f;
        }
    }
    along = Dot(&o->axis, step);
    motion->progress += along;
    AddAxis(&across, step, &o->axis, -along);
    Drift(&motion->drift, &motion->speed, &across);
}
