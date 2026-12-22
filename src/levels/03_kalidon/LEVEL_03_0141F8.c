/* RAC5 role
 * Symbol: func_0141F8
 * Name: SampleGroundHeight
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_014248. When it is found, stores its height as the y of the point.
 *   Stores the height through the second argument when that is set, and
 *   returns whether ground was found.
 * Evidence: func_014248 casts down from the point and reports whether the
 *   ground is within reach. One caller tests the result before it accepts a
 *   new position. The third argument is only passed on.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0141F8; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0141F8 */
typedef struct {
    char pad0[4];
    float f_04;
} Obj;

typedef struct {
    float f_00;
} Slot;

int func_014248(Obj *a0, float *out, int b, float x);

int func_0141F8(Obj *a0, Slot *a1, int b, float x)
{
    float t;
    int hit;

    hit = func_014248(a0, &t, b, x);
    if (hit)
        a0->f_04 = t;
    if (a1)
        a1->f_00 = t;
    return hit;
}
