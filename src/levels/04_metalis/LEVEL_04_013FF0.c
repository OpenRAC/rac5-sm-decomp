/* RAC5 role
 * Symbol: func_013FF0
 * Name: SampleGroundHeight
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_014040. When it is found, stores its height as the y of the point.
 *   Stores the height through the second argument when that is set, and
 *   returns whether ground was found.
 * Evidence: func_014040 casts down from the point and reports whether the
 *   ground is within reach. One caller tests the result before it accepts a
 *   new position. The third argument is only passed on.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x013FF0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x013FF0 */
typedef struct {
    float f0;
    float f1;
    float f2;
    float f3;
} Tmp;

typedef struct {
    char pad0[4];
    float f4;
} ObjA;

typedef struct {
    float f0;
} ObjB;

extern int func_014040(ObjA *, Tmp *, int b, float x);

int func_013FF0(ObjA *a0, ObjB *a1, int b, float x)
{
    Tmp t;
    int hit;

    hit = func_014040(a0, &t, b, x);
    if (hit) {
        a0->f4 = t.f0;
    }
    if (a1 != 0) {
        a1->f0 = t.f0;
    }
    return hit;
}
