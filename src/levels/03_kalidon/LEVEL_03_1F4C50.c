/* RAC5 role
 * Symbol: func_1F4C50
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_001F3140, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_096578 fills the four-word key and func_096750 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1F4C50; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1F4C50 */
extern char D_001F3140[];
extern void func_096578(void *, void *, void *, int, int, int, void *);
extern int func_096750(void *);

int func_1F4C50(void *first, void *second)
{
    char scratch[16];
    func_096578(scratch, first, D_001F3140, 72, 0, -1, second);
    return func_096750(scratch);
}
