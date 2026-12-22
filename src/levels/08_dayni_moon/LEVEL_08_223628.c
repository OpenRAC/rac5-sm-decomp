/* RAC5 role
 * Symbol: func_223628
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_00221B18, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_09E868 fills the four-word key and func_09EA40 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x223628; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x223628 */
extern char D_00221B18[];
extern void func_09E868(void *, void *, void *, int, int, int, void *);
extern int func_09EA40(void *);

int func_223628(void *first, void *second)
{
    char scratch[16];
    func_09E868(scratch, first, D_00221B18, 72, 0, -1, second);
    return func_09EA40(scratch);
}
