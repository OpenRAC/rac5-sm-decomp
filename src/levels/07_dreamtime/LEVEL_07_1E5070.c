/* RAC5 role
 * Symbol: func_1E5070
 * Name: DriftPoint
 * Kind: descriptive
 * Subsystem: Particles / Motion
 * Confidence: medium
 * Behavior: Starts from a constant step vector. When the scaled length of
 *   the direction exceeds a threshold, subtracts from the step the unit
 *   direction times the excess, capped by a limit, times the square of the
 *   time value and 4. Adds the step to the position, then moves it along the
 *   second axis with a sine at four times the phase and along the first axis
 *   with a cosine at twice the phase, each with amplitude 0.3 times the time
 *   value. The phase is wrapped to the range 0 to 2 pi and is not stored.
 * Evidence: The body calls only sqrtf, fabsf, sinf and cosf, and D_0022CB58
 *   is the constant step. What is moved, and whether the time value is a frame
 *   time, is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1E5070; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1E5070 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Motion {
    float phase;
    float scale;
    float limit;
    float threshold;
} Motion;

extern Vec3 D_0022CB58;

extern float sqrtf(float x);
extern float fabsf(float x);
extern float sinf(float x);
extern float cosf(float x);

static __inline__ void Copy3(Vec3 *out, Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Add3(Vec3 *v, Vec3 *a)
{
    v->x = v->x + a->x;
    v->y = v->y + a->y;
    v->z = v->z + a->z;
}

static __inline__ void AddMul3(Vec3 *v, Vec3 *a, float k)
{
    v->x = v->x + a->x * k;
    v->y = v->y + a->y * k;
    v->z = v->z + a->z * k;
}

static __inline__ float Normalize3(Vec3 *v)
{
    float lenSq;
    float len;
    float inv;

    lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq < 2.3841858e-07f)
        return 0.0f;
    len = sqrtf(lenSq);
    inv = 1.0f / len;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
    return len;
}

static __inline__ int IsZero(float x)
{
    return fabsf(x) <= 9.9999997e-06f;
}

static __inline__ float Wrap(float x, float low, float high)
{
    if (x < low)
        x = high - (low - x);
    else if (high < x)
        x = low + (x - high);
    return x;
}

void func_1E5070(Vec3 *pos, Vec3 *dir, Vec3 *axes, Motion *motion, float dt)
{
    Vec3 step;
    Vec3 d;
    float len;
    float over;
    float phase;

    Copy3(&step, &D_0022CB58);
    Copy3(&d, dir);
    len = Normalize3(&d);
    over = len * motion->scale - motion->threshold;
    if (!(unsigned char)IsZero(len) && over > 0.0f) {
        if (over > motion->limit)
            over = motion->limit;
        AddMul3(&step, &d, -over * dt * dt * 4.0f);
    }
    phase = Wrap(dt + motion->phase, 0.0f, 6.2831855f);
    Add3(pos, &step);
    AddMul3(pos, &axes[1], sinf(phase * 4.0f) * 0.3f * dt);
    AddMul3(pos, &axes[0], cosf(phase * 2.0f) * 0.3f * dt);
}
