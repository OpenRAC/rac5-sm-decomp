/* RAC5 role
 * Symbol: func_1E77D8
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_001E5CC8, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_096CB8 fills the four-word key and func_096E90 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1E77D8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1E77D8 */
extern char D_001E5CC8[];
extern void func_096CB8(void *, void *, void *, int, int, int, void *);
extern int func_096E90(void *);

int func_1E77D8(void *first, void *second)
{
    char scratch[16];
    func_096CB8(scratch, first, D_001E5CC8, 72, 0, -1, second);
    return func_096E90(scratch);
}
