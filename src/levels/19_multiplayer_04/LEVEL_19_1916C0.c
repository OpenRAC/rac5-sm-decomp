/* RAC5 role
 * Symbol: func_1916C0
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_0018FBB0, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_0879E0 fills the four-word key and func_087BB8 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1916C0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1916C0 */
extern char D_0018FBB0[];
extern void func_0879E0(void *, void *, void *, int, int, int, void *);
extern int func_087BB8(void *);

int func_1916C0(void *first, void *second)
{
    char scratch[16];
    func_0879E0(scratch, first, D_0018FBB0, 72, 0, -1, second);
    return func_087BB8(scratch);
}
