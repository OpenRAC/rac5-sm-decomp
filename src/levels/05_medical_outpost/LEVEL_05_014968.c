/* RAC5 role
 * Symbol: func_014968
 * Name: SampleGroundHeight
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_0149B8. When it is found, stores its height as the y of the point.
 *   Stores the height through the second argument when that is set, and
 *   returns whether ground was found.
 * Evidence: func_0149B8 casts down from the point and reports whether the
 *   ground is within reach. One caller tests the result before it accepts a
 *   new position. The third argument is only passed on.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x014968; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x014968 */
extern int func_0149B8(void *a0, float *out, void *a2, float x);
int func_014968(void *a0, void *a1, void *a2, float x)
{
    float v;
    int hit;

    hit = func_0149B8(a0, &v, a2, x);
    if (hit) {
        *(float *)((char *)a0 + 0x4) = v;
    }
    if (a1 != 0) {
        *(float *)a1 = v;
    }
    return hit;
}
