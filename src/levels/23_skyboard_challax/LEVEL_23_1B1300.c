/* RAC5 role
 * Symbol: func_1B1300
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_001AF7F0, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_08C368 fills the four-word key and func_08C540 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1B1300; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1B1300 */
extern char D_001AF7F0[];
extern void func_08C368(void *, void *, void *, int, int, int, void *);
extern int func_08C540(void *);

int func_1B1300(void *first, void *second)
{
    char scratch[16];
    func_08C368(scratch, first, D_001AF7F0, 72, 0, -1, second);
    return func_08C540(scratch);
}
