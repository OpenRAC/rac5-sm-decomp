/* RAC5 role
 * Symbol: func_014C20
 * Name: SampleGroundHeight
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_014C70. When it is found, stores its height as the y of the point.
 *   Stores the height through the second argument when that is set, and
 *   returns whether ground was found.
 * Evidence: func_014C70 casts down from the point and reports whether the
 *   ground is within reach. One caller tests the result before it accepts a
 *   new position. The third argument is only passed on.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x014C20; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x014C20 */
extern int func_014C70(void *a0, float *out, int b, float x);

int func_014C20(void *a0, void *a1, int b, float x)
{
    float v;
    int hit;

    hit = func_014C70(a0, &v, b, x);
    if (hit) {
        *(float *)((char *)a0 + 4) = v;
    }
    if (a1 != 0) {
        *(float *)a1 = v;
    }
    return hit;
}
