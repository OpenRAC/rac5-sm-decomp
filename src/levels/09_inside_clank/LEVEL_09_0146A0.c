/* RAC5 role
 * Symbol: func_0146A0
 * Name: SampleGroundHeight
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_0146F0. When it is found, stores its height as the y of the point.
 *   Stores the height through the second argument when that is set, and
 *   returns whether ground was found.
 * Evidence: func_0146F0 casts down from the point and reports whether the
 *   ground is within reach. One caller tests the result before it accepts a
 *   new position. The third argument is only passed on.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0146A0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0146A0 */
typedef struct {
    char pad_00[0x4];
    float f_04;
} Rec;

extern int func_0146F0(void *a0, float *a1, int b, float x);

int func_0146A0(Rec *a0, float *a1, int b, float x)
{
    float v;
    int hit;

    hit = func_0146F0(a0, &v, b, x);
    if (hit) {
        a0->f_04 = v;
    }
    if (a1) {
        *a1 = v;
    }
    return hit;
}
