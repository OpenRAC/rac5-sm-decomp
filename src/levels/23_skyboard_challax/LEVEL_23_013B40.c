/* RAC5 role
 * Symbol: func_013B40
 * Name: SnapHeightToGround
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_013B98 and fixed filters 0x38 and 0. When ground is found within
 *   reach, stores its height as the y of the point. Stores the height through
 *   the second argument when that is set, and returns the result of the probe.
 * Evidence: func_013B98 casts down from the point raised by the reach and
 *   returns 1 when the ground lies within the reach. The third argument is
 *   only passed on; the callee tests it for zero and then refuses surfaces
 *   with flag 1. The meaning of the filter value 0x38 is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x013B40; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x013B40 */
typedef struct {
    int f_00;
    float f_04;
} Obj;

extern long long func_013B98(void *point, float *height, int check, int mask, int value, float reach);

int func_013B40(Obj *a0, float *a1, int a2, float reach)
{
    float v;
    int r;

    r = ((int (*)(void *point, float *height, int check, int mask, int value, float reach))func_013B98)(a0, &v, a2, 0x38, 0, reach);
    if (r)
        a0->f_04 = v;
    if (a1 != 0)
        *a1 = v;
    return r;
}
