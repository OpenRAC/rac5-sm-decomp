/* RAC5 role
 * Symbol: func_1EE638
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_001ECB28, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_0987D0 fills the four-word key and func_0989A8 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1EE638; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1EE638 */
extern char D_001ECB28[];
extern void func_0987D0(void *, void *, void *, int, int, int, void *);
extern int func_0989A8(void *);

int func_1EE638(void *first, void *second)
{
    char scratch[16];
    func_0987D0(scratch, first, D_001ECB28, 72, 0, -1, second);
    return func_0989A8(scratch);
}
