/* RAC5 role
 * Symbol: func_1F8020
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_001F6510, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_099A40 fills the four-word key and func_099C18 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1F8020; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1F8020 */
extern char D_001F6510[];
extern void func_099A40(void *, void *, void *, int, int, int, void *);
extern int func_099C18(void *);

int func_1F8020(void *first, void *second)
{
    char scratch[16];
    func_099A40(scratch, first, D_001F6510, 72, 0, -1, second);
    return func_099C18(scratch);
}
