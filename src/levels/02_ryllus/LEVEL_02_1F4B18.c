/* RAC5 role
 * Symbol: func_1F4B18
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_001F3008, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_09D018 fills the four-word key and func_09D1F0 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1F4B18; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1F4B18 */
extern char D_001F3008[];
extern void func_09D018(void *, void *, void *, int, int, int, void *);
extern int func_09D1F0(void *);

int func_1F4B18(void *first, void *second)
{
    char scratch[16];
    func_09D018(scratch, first, D_001F3008, 72, 0, -1, second);
    return func_09D1F0(scratch);
}
