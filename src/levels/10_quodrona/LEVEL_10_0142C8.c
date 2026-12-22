/* RAC5 role
 * Symbol: func_0142C8
 * Name: SnapHeightToGround
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_014320 and fixed filters 0x38 and 0. When ground is found within
 *   reach, stores its height as the y of the point. Stores the height through
 *   the second argument when that is set, and returns the result of the probe.
 * Evidence: func_014320 casts down from the point raised by the reach and
 *   returns 1 when the ground lies within the reach. The third argument is
 *   only passed on; the callee tests it for zero and then refuses surfaces
 *   with flag 1. The meaning of the filter value 0x38 is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0142C8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0142C8 */
typedef struct {
    char pad0[4];
    float f_04;
} Obj;

typedef struct {
    float f_00;
} Slot;

long long func_014320(Obj *a0, float *out, int a2, int a3, int a4, float reach);

int func_0142C8(Obj *a0, Slot *a1, int a2, float f)
{
    float t;
    int r;

    r = ((int (*)(Obj *a0, float *out, int a2, int a3, int a4, float reach))func_014320)(a0, &t, a2, 0x38, 0, f);
    if (r)
        a0->f_04 = t;
    if (a1)
        a1->f_00 = t;
    return r;
}
