/* RAC5 role
 * Symbol: func_0138D0
 * Name: SnapHeightToGround
 * Kind: descriptive
 * Subsystem: World query / Ground probe
 * Confidence: high
 * Behavior: Looks for ground within the given reach of a point with
 *   func_013928 and fixed filters 0x38 and 0. When ground is found within
 *   reach, stores its height as the y of the point. Stores the height through
 *   the second argument when that is set, and returns the result of the probe.
 * Evidence: func_013928 casts down from the point raised by the reach and
 *   returns 1 when the ground lies within the reach. The third argument is
 *   only passed on; the callee tests it for zero and then refuses surfaces
 *   with flag 1. The meaning of the filter value 0x38 is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0138D0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0138D0 */
typedef struct {
    char pad[0x04];
    float f04;
} S;

typedef struct {
    float f00;
} S2;

long long func_013928(void *a0, float *a1, int a2, int a3, int t0, float reach);

int func_0138D0(S *a0, S2 *a1, int a2, float f)
{
    float buf[2];
    int r;

    r = ((int (*)(void *a0, float *a1, int a2, int a3, int t0, float reach))func_013928)(a0, buf, a2, 0x38, 0, f);
    if (r)
        a0->f04 = buf[0];
    if (a1)
        a1->f00 = buf[0];
    return r;
}
