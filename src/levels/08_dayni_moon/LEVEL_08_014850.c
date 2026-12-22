/* RAC5 role
 * Symbol: func_014850
 * Name: SnapHeightToGround
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_0148A8 and fixed filters 0x38 and 0. When ground is found within
 *   reach, stores its height as the y of the point. Stores the height through
 *   the second argument when that is set, and returns the result of the probe.
 * Evidence: func_0148A8 casts down from the point raised by the reach and
 *   returns 1 when the ground lies within the reach. The third argument is
 *   only passed on; the callee tests it for zero and then refuses surfaces
 *   with flag 1. The meaning of the filter value 0x38 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x014850; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x014850 */
extern long long func_0148A8(void *a0, void *a1, int a2, int a3, int a4, float reach);

int func_014850(char *a0, char *a1, int a2, float f)
{
    float b[4];
    int r;

    r = ((int (*)(void *a0, void *a1, int a2, int a3, int a4, float reach))func_0148A8)(a0, b, a2, 0x38, 0, f);
    if (r) {
        *(float *)(a0 + 4) = b[0];
    }
    if (a1 != 0) {
        *(float *)a1 = b[0];
    }
    return r;
}
