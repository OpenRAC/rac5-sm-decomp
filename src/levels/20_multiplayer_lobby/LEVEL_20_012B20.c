/* RAC5 role
 * Symbol: func_012B20
 * Name: SnapHeightToGround
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_012B78 and fixed filters 0x38 and 0. When ground is found within
 *   reach, stores its height as the y of the point. Stores the height through
 *   the second argument when that is set, and returns the result of the probe.
 * Evidence: func_012B78 casts down from the point raised by the reach and
 *   returns 1 when the ground lies within the reach. The third argument is
 *   only passed on; the callee tests it for zero and then refuses surfaces
 *   with flag 1. The meaning of the filter value 0x38 is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x012B20; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x012B20 */
typedef struct {
    float f0;
    float f1;
    float f2;
    float f3;
} Tmp;

typedef struct {
    char pad0[4];
    float f4;
} ObjA;

typedef struct {
    float f0;
} ObjB;

extern long long func_012B78(ObjA *, Tmp *, int, int, int, float reach);

int func_012B20(ObjA *a0, ObjB *a1, int a2, float f)
{
    Tmp t;
    int r;

    r = ((int (*)(ObjA *, Tmp *, int, int, int, float reach))func_012B78)(a0, &t, a2, 0x38, 0, f);
    if (r) {
        a0->f4 = t.f0;
    }
    if (a1 != 0) {
        a1->f0 = t.f0;
    }
    return r;
}
