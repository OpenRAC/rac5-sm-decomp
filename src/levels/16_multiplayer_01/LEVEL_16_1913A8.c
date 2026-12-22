/* RAC5 role
 * Symbol: func_1913A8
 * Name: FindOrAddKeyedEffectGroup
 * Kind: inferred
 * Subsystem: Effects / Key curves
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed id, the handler
 *   D_0018F898, the size 72 and an extra value, and returns the index of its
 *   cached record.
 * Evidence: func_087530 fills the four-word key and func_087708 finds it
 *   among the cached records, or creates a record, and returns the index. The
 *   function that prepares the two effect records passes its id and its last
 *   argument. The use of the extra value is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1913A8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x1913A8 */
extern char D_0018F898[];
extern void func_087530(void *, void *, void *, int, int, int, void *);
extern int func_087708(void *);

int func_1913A8(void *first, void *second)
{
    char scratch[16];
    func_087530(scratch, first, D_0018F898, 72, 0, -1, second);
    return func_087708(scratch);
}
