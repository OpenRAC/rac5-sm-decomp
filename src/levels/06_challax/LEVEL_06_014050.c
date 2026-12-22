/* RAC5 role
 * Symbol: func_014050
 * Name: SampleGroundHeight
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_0140A0. When it is found, stores its height as the y of the point.
 *   Stores the height through the second argument when that is set, and
 *   returns whether ground was found.
 * Evidence: func_0140A0 casts down from the point and reports whether the
 *   ground is within reach. One caller tests the result before it accepts a
 *   new position. The third argument is only passed on.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x014050; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x014050 */
typedef struct {
    float f00;
    float f04;
} S;

typedef struct {
    float f00;
} T;

int func_0140A0(void *this, float *out, int c, float x);

int func_014050(S *s, T *b, int c, float x)
{
    float v;
    int hit;

    hit = func_0140A0(s, &v, c, x);
    if (hit) {
        s->f04 = v;
    }
    if (b) {
        b->f00 = v;
    }
    return hit;
}
