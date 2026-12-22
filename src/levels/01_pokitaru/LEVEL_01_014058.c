/* RAC5 role
 * Symbol: func_014058
 * Name: SnapHeightToGround
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_0140B0 and fixed filters 0x38 and 0. When ground is found within
 *   reach, stores its height as the y of the point. Stores the height through
 *   the second argument when that is set, and returns the result of the probe.
 * Evidence: func_0140B0 casts down from the point raised by the reach and
 *   returns 1 when the ground lies within the reach. The third argument is
 *   only passed on; the callee tests it for zero and then refuses surfaces
 *   with flag 1. The meaning of the filter value 0x38 is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x014058; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x014058 */
/* LEVEL_03:014078 -- asks func_0140B0 for a float (size 0x38) and copies it
   into both records when they are non-null. */
long long func_0140B0(int a0, float *out, int a2, int a3, int a4, float reach);

int func_014058(int a0, int a1, int a2, float f)
{
    float v;
    int r;

    r = ((int (*)(int a0, float *out, int a2, int a3, int a4, float reach))func_0140B0)(a0, &v, a2, 0x38, 0, f);
    if (r) {
        *(float *)(a0 + 4) = v;
    }
    if (a1 != 0) {
        *(float *)a1 = v;
    }
    return r;
}
