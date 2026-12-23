/* RAC5 role
 * Symbol: func_18EF60
 * Name: ChooseBlockedState
 * Kind: descriptive
 * Subsystem: Enemies / State selection
 * Confidence: medium
 * Behavior: Tells whether an enemy has to give way before it chooses its
 *   next state. Returns 6 when a flag byte of its state record is set.
 *   Otherwise it looks for a neighbour closer than 2 units, or 2.5 units in
 *   state 5, and returns 5 when there was one, else 1.
 * Evidence: func_18FDF8 compares squared flat distances with the limit,
 *   moves the object away from the first neighbour that is too close and
 *   returns 1 in that case. LEVEL_01:0x18EFC0 uses every result but 1 as the
 *   next state. What the flag byte means is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x18EF60; one complete USA placement
 */

/* LEVEL_01.REL:0x18EF60 */
extern int func_18FDF8(unsigned char *object, float limit);

int func_18EF60(unsigned char *a0)
{
    unsigned char *q;
    float f;
    int r;

    q = *(unsigned char **)(a0 + 0x58);
    if (q[0x4F9] != 0) {
        return 6;
    }
    f = 4.0f;
    if (a0[0x45] == 5) {
        f = 6.25f;
    }
    r = func_18FDF8(a0, f);
    if (r != 0) {
        return 5;
    }
    return 1;
}
