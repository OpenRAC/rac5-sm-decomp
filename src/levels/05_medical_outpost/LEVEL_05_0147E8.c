/* RAC5 role
 * Symbol: func_0147E8
 * Name: SnapHeightToGround
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_014840 and fixed filters 0x38 and 0. When ground is found within
 *   reach, stores its height as the y of the point. Stores the height through
 *   the second argument when that is set, and returns the result of the probe.
 * Evidence: func_014840 casts down from the point raised by the reach and
 *   returns 1 when the ground lies within the reach. The third argument is
 *   only passed on; the callee tests it for zero and then refuses surfaces
 *   with flag 1. The meaning of the filter value 0x38 is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0147E8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0147E8 */
typedef struct {
    char pad_00[0x4];
    float f_04;
} Rec;

extern long long func_014840(void *a0, float *a1, int a2, int a3, int a4, float reach);

int func_0147E8(Rec *a0, float *a1, int a2, float f)
{
    float v;
    int r;

    r = ((int (*)(void *a0, float *a1, int a2, int a3, int a4, float reach))func_014840)(a0, &v, a2, 0x38, 0, f);
    if (r) {
        a0->f_04 = v;
    }
    if (a1) {
        *a1 = v;
    }
    return r;
}
