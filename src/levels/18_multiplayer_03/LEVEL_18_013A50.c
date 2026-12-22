/* RAC5 role
 * Symbol: func_013A50
 * Name: SnapHeightToGround
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_013AA8 and fixed filters 0x38 and 0. When ground is found within
 *   reach, stores its height as the y of the point. Stores the height through
 *   the second argument when that is set, and returns the result of the probe.
 * Evidence: func_013AA8 casts down from the point raised by the reach and
 *   returns 1 when the ground lies within the reach. The third argument is
 *   only passed on; the callee tests it for zero and then refuses surfaces
 *   with flag 1. The meaning of the filter value 0x38 is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x013A50; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x013A50 */
typedef struct {
    float f00;
    float f04;
} S;

typedef struct {
    float f00;
} T;

long long func_013AA8(void *this, float *out, int c, int d, int e, float reach);

int func_013A50(S *s, T *b, int c, float f)
{
    float v;
    int r;

    r = ((int (*)(void *this, float *out, int c, int d, int e, float reach))func_013AA8)(s, &v, c, 0x38, 0, f);
    if (r) {
        s->f04 = v;
    }
    if (b) {
        b->f00 = v;
    }
    return r;
}
