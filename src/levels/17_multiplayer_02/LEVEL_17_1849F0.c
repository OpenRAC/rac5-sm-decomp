/* RAC5 role
 * Symbol: func_1849F0
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_00182EE0, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_087F70 fills the four-word key and func_088148 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1849F0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1849F0 */
extern char D_00182EE0[];
extern void func_087F70(void *, void *, void *, int, int, int, void *);
extern int func_088148(void *);

int func_1849F0(void *first, void *second)
{
    char scratch[16];
    func_087F70(scratch, first, D_00182EE0, 72, 0, -1, second);
    return func_088148(scratch);
}
