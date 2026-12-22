/* RAC5 role
 * Symbol: func_1CD6C8
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_001CBBB8, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_08F598 fills the four-word key and func_08F770 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1CD6C8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1CD6C8 */
extern char D_001CBBB8[];
extern void func_08F598(void *, void *, void *, int, int, int, void *);
extern int func_08F770(void *);

int func_1CD6C8(void *first, void *second)
{
    char scratch[16];
    func_08F598(scratch, first, D_001CBBB8, 72, 0, -1, second);
    return func_08F770(scratch);
}
