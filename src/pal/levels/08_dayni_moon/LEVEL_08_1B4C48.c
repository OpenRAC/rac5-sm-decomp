/* RAC5 role
 * Symbol: func_1B4C48
 * Name: ComputeLaunchDirection
 * Kind: descriptive
 * Subsystem: Vector math / Ballistics
 * Confidence: medium
 * Behavior: Computes the direction in which a body must leave one point to
 *   reach another in a fixed flight time. The time is D_0026F9B8 divided by a
 *   factor from func_0274E8. The vertical part gets the height difference per
 *   time plus a term that grows with the time, and the result is written as a
 *   unit vector.
 * Evidence: The added term about 0.008 times the time compensates a constant
 *   downward acceleration. func_0274E8 is an accepted lookup that returns a
 *   factor between 0.7 and 1.0. The caller is not identified.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1B60E8
 */

/* LEVEL_08.REL:0x1B60E8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern float D_0026F9B8;
extern float func_0274E8(void);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length = Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    float scale = 1.0f / length;

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

void func_1B4C48(Vec3 *out, const Vec3 *from, const Vec3 *to)
{
    Vec3 delta;
    float frames;
    float rate;

    Sub(&delta, to, from);
    frames = D_0026F9B8 / func_0274E8();
    out->y = delta.y / frames + frames * (0.005555556f * STEP * STEP);
    rate = 1.0f / frames;
    out->x = rate * delta.x;
    out->z = rate * delta.z;
    Normalize(out);
}
