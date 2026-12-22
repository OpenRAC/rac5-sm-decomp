/* RAC5 role
 * Symbol: func_0149D0
 * Name: SampleGroundHeight
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_014A20. When it is found, stores its height as the y of the point.
 *   Stores the height through the second argument when that is set, and
 *   returns whether ground was found.
 * Evidence: func_014A20 casts down from the point and reports whether the
 *   ground is within reach. One caller tests the result before it accepts a
 *   new position. The third argument is only passed on.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0149D0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0149D0 */
typedef struct {
    float f_00;
    float f_04;
} Rec;

int func_014A20(Rec *a0, float *out, int b, float x);

int func_0149D0(Rec *a0, Rec *a1, int b, float x)
{
    float v;
    int hit;

    hit = func_014A20(a0, &v, b, x);
    if (hit) a0->f_04 = v;
    if (a1) a1->f_00 = v;
    return hit;
}
