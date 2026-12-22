/* RAC5 role
 * Symbol: func_014D58
 * Name: StepLoopAndFollow
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: medium
 * Behavior: Moves a leading point along a closed point list by the step
 *   length times a scale with func_0148C8, then moves a second point toward it
 *   by the step length, unless both are almost at the same place. Returns the
 *   result of func_0148C8.
 * Evidence: func_0148C8 moves a position along the list, can report the
 *   progress through its sixth argument and returns 1 at the last point. The
 *   direction output of that call is not requested. The kind of object that
 *   uses the two points is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x014D58; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x014D58 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern int func_0148C8(Vec3 *q, int a, int b, int c, int d, float *progress, float f);
extern float sqrtf(float x);

int func_014D58(Vec3 *p, Vec3 *q, int a, int b, int c, float *progress, float k, float m)
{
    Vec3 d;
    int r;
    float len2;
    float inv;

    r = func_0148C8(q, a, b, c, 0, progress, k * m);
    d.x = q->x - p->x;
    d.y = q->y - p->y;
    d.z = q->z - p->z;
    len2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (!(len2 < 2.384185791015625e-07f)) {
        inv = k / sqrtf(len2);
        d.x = d.x * inv;
        d.y = d.y * inv;
        d.z = d.z * inv;
    }
    p->x = p->x + d.x;
    p->y = p->y + d.y;
    p->z = p->z + d.z;
    return r;
}
