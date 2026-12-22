/* RAC5 role
 * Symbol: func_1CF278
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_001CD768, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_094040 fills the four-word key and func_094218 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1CF278; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1CF278 */
extern char D_001CD768[];
extern void func_094040(void *, void *, void *, int, int, int, void *);
extern int func_094218(void *);

int func_1CF278(void *first, void *second)
{
    char scratch[16];
    func_094040(scratch, first, D_001CD768, 72, 0, -1, second);
    return func_094218(scratch);
}
