/* RAC5 role
 * Symbol: func_014520
 * Name: SnapHeightToGround
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_014578 and fixed filters 0x38 and 0. When ground is found within
 *   reach, stores its height as the y of the point. Stores the height through
 *   the second argument when that is set, and returns the result of the probe.
 * Evidence: func_014578 casts down from the point raised by the reach and
 *   returns 1 when the ground lies within the reach. The third argument is
 *   only passed on; the callee tests it for zero and then refuses surfaces
 *   with flag 1. The meaning of the filter value 0x38 is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x014520; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x014520 */
typedef struct {
    float f_00;
    float f_04;
} Rec;

long long func_014578(Rec *a0, float *out, int a2, int a3, int a4, float reach);

int func_014520(Rec *a0, Rec *a1, int a2, float f)
{
    float v;
    int r;

    r = ((int (*)(Rec *a0, float *out, int a2, int a3, int a4, float reach))func_014578)(a0, &v, a2, 0x38, 0, f);
    if (r) a0->f_04 = v;
    if (a1) a1->f_00 = v;
    return r;
}
