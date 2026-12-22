/* RAC5 role
 * Symbol: func_1C85E8
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_001C6AD8, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_0930A0 fills the four-word key and func_093278 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1C85E8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1C85E8 */
extern char D_001C6AD8[];
extern void func_0930A0(void *, void *, void *, int, int, int, void *);
extern int func_093278(void *);

int func_1C85E8(void *first, void *second)
{
    char scratch[16];
    func_0930A0(scratch, first, D_001C6AD8, 72, 0, -1, second);
    return func_093278(scratch);
}
