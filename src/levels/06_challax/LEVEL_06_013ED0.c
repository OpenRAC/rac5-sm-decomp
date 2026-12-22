/* RAC5 role
 * Symbol: func_013ED0
 * Name: SnapHeightToGround
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_013F28 and fixed filters 0x38 and 0. When ground is found within
 *   reach, stores its height as the y of the point. Stores the height through
 *   the second argument when that is set, and returns the result of the probe.
 * Evidence: func_013F28 casts down from the point raised by the reach and
 *   returns 1 when the ground lies within the reach. The third argument is
 *   only passed on; the callee tests it for zero and then refuses surfaces
 *   with flag 1. The meaning of the filter value 0x38 is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x013ED0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x013ED0 */
typedef struct {
    char pad[4];
    float v;
} Obj;

extern long long func_013F28(Obj *a, float *buf, int c, int d, int e, float reach);

int func_013ED0(Obj *a0, float *a1, int a2, float f)
{
    float buf;
    int r;

    r = ((int (*)(Obj *a, float *buf, int c, int d, int e, float reach))func_013F28)(a0, &buf, a2, 0x38, 0, f);
    if (r)
        a0->v = buf;
    if (a1)
        *a1 = buf;
    return r;
}
