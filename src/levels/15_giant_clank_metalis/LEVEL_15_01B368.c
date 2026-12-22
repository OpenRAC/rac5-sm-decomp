/* RAC5 role
 * Symbol: func_01B368
 * Name: ClipProbeStep
 * Kind: inferred
 * Subsystem: Physics / Probe
 * Confidence: medium
 * Behavior: Measures how far a probe can travel. When the measured distance
 *   is not below the limit it returns 0. Otherwise it stores the vector
 *   between the two points, a correction vector, the corrected contact point
 *   and the distance, and returns 1. For a distance below 0.001 the correction
 *   follows the returned direction instead of the vector between the points.
 *   The last argument is not read.
 * Evidence: func_01B0D8 returns the distance and fills the direction, and
 *   the correction is the vector scaled by one minus limit over distance. The
 *   two integer arguments are only passed on.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x01B368, LEVEL_21.REL + 0x01B368; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x01B368 */
extern float func_01B0D8(float *q, char *buf, float *from, float step, int a, int b, int c);

int func_01B368(float *out, float *p1, float *o2, float *tmp, float *dist, float *p3, float *p2, int a, float maxd, int b, int unused)
{
    float d;
    float k;

    d = func_01B0D8(p1, (char *)p3, p2, maxd, a, b, 0);
    if (maxd <= d)
        return 0;
    tmp[0] = p1[0] - p2[0];
    tmp[1] = p1[1] - p2[1];
    tmp[2] = p1[2] - p2[2];
    if (d < 0.001f) {
        o2[0] = maxd * p3[0];
        o2[1] = maxd * p3[1];
        o2[2] = maxd * p3[2];
    } else {
        k = 1.0f - maxd / d;
        o2[0] = k * tmp[0];
        o2[1] = k * tmp[1];
        o2[2] = k * tmp[2];
    }
    out[0] = p2[0] + o2[0];
    out[1] = p2[1] + o2[1];
    out[2] = p2[2] + o2[2];
    *dist = d;
    return 1;
}
