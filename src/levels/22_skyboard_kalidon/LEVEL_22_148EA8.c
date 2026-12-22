/* RAC5 role
 * Symbol: func_148EA8
 * Name: SteerTowardTarget
 * Kind: descriptive
 * Subsystem: Movement / Steering
 * Confidence: high
 * Behavior: Moves a point one step toward a target. It splits the velocity
 *   into a part along the way to the target and a sideways part, reduces the
 *   sideways part by the braking rate, and adds acceleration along the way.
 *   When the point already moves toward the target and the remaining distance
 *   is shorter than the braking distance, it brakes instead. The new velocity
 *   is stored and added to the position. Null pointers and rates that are not
 *   positive are ignored.
 * Evidence: The body has no callee except the square root and the absolute
 *   value. The braking distance is computed from the speed along the way and
 *   the braking rate, and D_001752D8 is copied where a part must vanish, so it
 *   is taken as the zero vector. The callers were not checked.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x148EA8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x148EA8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Flag {
    unsigned char value;
} Flag;

extern Vec3 D_001752D8;

extern float sqrtf(float x);
extern float fabsf(float x);

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *out, Vec3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void ScaleBy(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void SetLength(Vec3 *out, Vec3 *in, float length)
{
    float sq = Dot(in, in);

    Scale(out, in, length / sqrtf(sq));
}

static inline float StopDistance(Vec3 *vel, float brake)
{
    float len = Length(vel);

    return len / brake * (len * 0.5f) + len * 0.5f;
}

static inline Flag IsNear(float a, float b, float eps)
{
    Flag near;

    near.value = fabsf(a - b) <= eps;
    return near;
}

static inline Flag SamePoint(Vec3 *a, Vec3 *b, float eps)
{
    Flag same;

    same.value = 0;
    if (IsNear(a->x, b->x, eps).value && IsNear(a->y, b->y, eps).value && IsNear(a->z, b->z, eps).value)
        same.value = 1;
    return same;
}

void func_148EA8(Vec3 *pos, Vec3 *target, Vec3 *vel, float accel, float brake)
{
    Vec3 way;
    Vec3 along;
    Vec3 side;
    Vec3 step;
    float len;

    if (pos == 0 || target == 0 || vel == 0 || accel <= 0.0f || brake <= 0.0f)
        return;
    Sub(&way, target, pos);
    if (!SamePoint(&way, &D_001752D8, 0.00001f).value) {
        Scale(&along, &way, Dot(&way, vel) / Dot(&way, &way));
    } else {
        Copy(&along, &D_001752D8);
    }
    Sub(&side, vel, &along);
    len = Length(&side);
    if (len > brake) {
        ScaleBy(&side, 1.0f - brake / len);
    } else {
        Copy(&side, &D_001752D8);
    }
    if (Dot(&way, &way) > 2.3841858e-7f) {
        if (Dot(&along, &way) < 0.0f) {
            SetLength(&step, &way, accel);
            Add(&along, &along, &step);
        } else {
            float stop = StopDistance(&along, brake);

            if (Length(&way) < stop) {
                SetLength(&step, &way, brake);
                Sub(&along, &along, &step);
            } else {
                SetLength(&step, &way, accel);
                Add(&along, &along, &step);
            }
        }
    }
    Add(vel, &along, &side);
    Add(pos, pos, vel);
}
