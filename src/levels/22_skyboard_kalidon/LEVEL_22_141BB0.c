/* RAC5 role
 * Symbol: func_141BB0
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_001400A0, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_087718 fills the four-word key and func_0878F0 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x141BB0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x141BB0 */
extern char D_001400A0[];
extern void func_087718(void *, void *, void *, int, int, int, void *);
extern int func_0878F0(void *);

int func_141BB0(void *first, void *second)
{
    char scratch[16];
    func_087718(scratch, first, D_001400A0, 72, 0, -1, second);
    return func_0878F0(scratch);
}
