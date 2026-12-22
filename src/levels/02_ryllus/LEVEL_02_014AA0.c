/* RAC5 role
 * Symbol: func_014AA0
 * Name: SnapHeightToGround
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_014AF8 and fixed filters 0x38 and 0. When ground is found within
 *   reach, stores its height as the y of the point. Stores the height through
 *   the second argument when that is set, and returns the result of the probe.
 * Evidence: func_014AF8 casts down from the point raised by the reach and
 *   returns 1 when the ground lies within the reach. The third argument is
 *   only passed on; the callee tests it for zero and then refuses surfaces
 *   with flag 1. The meaning of the filter value 0x38 is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x014AA0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x014AA0 */
/* LEVEL_03:014078 -- asks func_014AF8 for a float (size 0x38) and copies it
   into both records when they are non-null. */
long long func_014AF8(int a0, float *out, int a2, int a3, int a4, float reach);

int func_014AA0(int a0, int a1, int a2, float f)
{
    float v;
    int r;

    r = ((int (*)(int a0, float *out, int a2, int a3, int a4, float reach))func_014AF8)(a0, &v, a2, 0x38, 0, f);
    if (r) {
        *(float *)(a0 + 4) = v;
    }
    if (a1 != 0) {
        *(float *)a1 = v;
    }
    return r;
}
