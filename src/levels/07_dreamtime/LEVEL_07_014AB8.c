/* RAC5 role
 * Symbol: func_014AB8
 * Name: SnapHeightToGround
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_014B10 and fixed filters 0x38 and 0. When ground is found within
 *   reach, stores its height as the y of the point. Stores the height through
 *   the second argument when that is set, and returns the result of the probe.
 * Evidence: func_014B10 casts down from the point raised by the reach and
 *   returns 1 when the ground lies within the reach. The third argument is
 *   only passed on; the callee tests it for zero and then refuses surfaces
 *   with flag 1. The meaning of the filter value 0x38 is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x014AB8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x014AB8 */
extern long long func_014B10(void *a0, float *out, int a2, int a3, int a4, float reach);

int func_014AB8(void *a0, float *a1, int a2, float height)
{
    float f;
    int r;

    r = ((int (*)(void *a0, float *out, int a2, int a3, int a4, float reach))func_014B10)(a0, &f, a2, 56, 0, height);
    if (r != 0) {
        *(float *)((char *)a0 + 4) = f;
    }
    if (a1 != 0) {
        *a1 = f;
    }
    return r;
}
