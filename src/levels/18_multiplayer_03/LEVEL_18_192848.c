/* RAC5 role
 * Symbol: func_192848
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_00190D38, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_086E78 fills the four-word key and func_087050 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x192848; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x192848 */
extern char D_00190D38[];
extern void func_086E78(void *, void *, void *, int, int, int, void *);
extern int func_087050(void *);

int func_192848(void *first, void *second)
{
    char scratch[16];
    func_086E78(scratch, first, D_00190D38, 72, 0, -1, second);
    return func_087050(scratch);
}
