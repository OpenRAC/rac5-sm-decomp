/* RAC5 role
 * Symbol: func_16F680
 * Name: TriggerObjectsNearPoint
 * Kind: descriptive
 * Subsystem: Level object / Contact trigger
 * Confidence: medium
 * Behavior: Collects up to 16 objects within the given radius of a point and
 *   lets func_2025E8 set the state of each one that has the class wanted by
 *   func_2025D0.
 * Evidence: func_01CD60 collects the objects near a point within the radius
 *   that it gets as its float argument; the two masks come from D_00278508 and
 *   D_0027850C. func_2025E8 changes the state from 0 to 1. LEVEL_08:0x16F718
 *   calls it for a point above one object with the radius 0.75 and for up to
 *   twelve linked objects with the radius 1.0. The class is not identified.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16F680; one complete USA placement
 */

/* LEVEL_08.REL:0x16F680 */
extern int D_00278508;
extern int D_0027850C;
extern unsigned int func_01CD60(void *a, int b, void *c, int d, int e, int f, int g, float radius);
extern int func_2025D0(void *a);
extern void func_2025E8(void *a);

void func_16F680(void *a0, float radius)
{
    void *buf[16];
    unsigned int n;
    unsigned int i;
    void *h;

    n = func_01CD60(buf, 16, a0, -1, D_00278508, D_0027850C, 1, radius);
    for (i = 0; i < n; i++) {
        h = buf[i];
        if (func_2025D0(h) != 0) {
            func_2025E8(h);
        }
    }
}
