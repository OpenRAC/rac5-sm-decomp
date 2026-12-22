/* RAC5 role
 * Symbol: func_024150
 * Name: TraceLineToPoint
 * Kind: descriptive
 * Subsystem: Collision / Line test
 * Confidence: medium
 * Behavior: Computes the unit direction and the distance from one point to
 *   another and passes the start, the direction and the distance to
 *   func_024070. Returns its result. The length is 0 when both points are
 *   almost equal.
 * Evidence: func_024070 walks up to 16 found entries and returns 0 when one
 *   of them blocks the line, else 1. Callers use it as a line of sight test
 *   between an actor and the player. Which kinds of entries count is not
 *   described here.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x024150; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x024150 */
extern float sqrtf(float);
extern int func_024070(float *, float *, float);

int func_024150(float *obj, float *p)
{
    float d[3];
    float len;
    float l2;
    d[0] = p[0] - obj[0];
    d[1] = p[1] - obj[1];
    d[2] = p[2] - obj[2];
    l2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (l2 < 2.384185791015625e-07f) {
        len = 0.0f;
    } else {
        float inv;
        float r = sqrtf(l2);
        inv = 1.0f / r;
        d[0] = d[0] * inv;
        d[1] = d[1] * inv;
        d[2] = d[2] * inv;
        len = r;
    }
    return func_024070(obj, d, len);
}
