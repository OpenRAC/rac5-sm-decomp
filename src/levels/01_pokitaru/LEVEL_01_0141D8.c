/* RAC5 role
 * Symbol: func_0141D8
 * Name: SampleGroundHeight
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_014228. When it is found, stores its height as the y of the point.
 *   Stores the height through the second argument when that is set, and
 *   returns whether ground was found.
 * Evidence: func_014228 casts down from the point and reports whether the
 *   ground is within reach. One caller tests the result before it accepts a
 *   new position. The third argument is only passed on.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0141D8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0141D8 */
typedef struct {
    char  pad[0x04];
    float f04;
} Obj;

extern int func_014228(Obj *, float *, int b, float x);

int func_0141D8(Obj *o, float *p, int b, float x)
{
    float v;
    int hit;

    hit = func_014228(o, &v, b, x);
    if (hit)
        o->f04 = v;
    if (p != 0)
        *p = v;
    return hit;
}
