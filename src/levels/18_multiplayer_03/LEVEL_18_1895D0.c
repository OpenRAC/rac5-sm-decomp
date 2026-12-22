/* RAC5 role
 * Symbol: func_1895D0
 * Name: FollowGroundHeight
 * Kind: descriptive
 * Subsystem: Movement / Ground following
 * Confidence: high
 * Behavior: Keeps the height of an object on the ground. It probes downwards
 *   from 1.25 above the object and stores the ground height as the target.
 *   When the target changes it restarts the blend from the current height, and
 *   while the blend is not complete it advances it by one third and writes the
 *   interpolated height to the object.
 * Evidence: func_01DAC8 returns the distance to the surface below a point
 *   and that distance is subtracted from the probe height. Both comparisons
 *   use a tolerance of 0.00001. The meaning of the mask 0x858 is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1895D0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x1895D0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float f[8];
} Hit;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
} Obj;

typedef struct {
    float from;
    float to;
    float t;
} Blend;

extern float fabsf(float x);
extern int func_01DAC8(float *distance, Hit *hit, Vec3 *pos, int mask, int filter, float height);

static __inline__ void Copy3(Vec3 *dst, const Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ int Same(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

void func_1895D0(Obj *o, Blend *blend)
{
    Hit hit;
    Vec3 pos;
    float distance;
    float previous;
    unsigned char unchanged;
    unsigned char finished;

    Copy3(&pos, &o->pos);
    pos.y += 1.25f;
    previous = blend->to;
    if (func_01DAC8(&distance, &hit, &pos, 0x858, 0, 4.45f)) {
        blend->to = pos.y - distance;
    }
    unchanged = Same(previous, blend->to);
    if (!unchanged) {
        blend->from = o->pos.y;
        blend->t = 0.0f;
    }
    finished = Same(blend->t, 1.0f);
    if (!finished) {
        blend->t += 0.33333334f;
        if (blend->t > 1.0f) {
            blend->t = 1.0f;
        }
        o->pos.y = Lerp(blend->from, blend->to, blend->t);
    }
}
