/* RAC5 role
 * Symbol: func_11F430
 * Name: EndOwnedEffect
 * Kind: inferred
 * Subsystem: Giant Clank / Cannon ball
 * Confidence: medium
 * Behavior: Sets the words at 0xA0 and 0xA4 of a record to 4 and 0. When the
 *   record holds an effect at 0x50, ends that effect with func_115C28 and
 *   clears the pointer. The second argument is not read.
 * Evidence: func_115C28 sets the end mark of the effect. The cannon ball
 *   update calls this function and passes a table address as the second
 *   argument. The meaning of the value 4 is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x11F430, LEVEL_21.REL + 0x11F430; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x11F430 */
struct R {
    char pad0[0x50];
    void *p50;
    char pad54[0x4c];
    int i_a0;
    int i_a4;
};
extern void func_115C28(void *);

void func_11F430(struct R *r, void *unused)
{
    r->i_a0 = 4;
    r->i_a4 = 0;
    if (r->p50 != 0) {
        func_115C28(r->p50);
        r->p50 = 0;
    }
}
