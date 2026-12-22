/* RAC5 role
 * Symbol: func_131B70
 * Name: UpdateObjectPool
 * Kind: inferred
 * Subsystem: Multiplayer / Object pool
 * Confidence: medium
 * Behavior: Goes through the objects of a pool. For every active one it
 *   shuts the object down when flag 1 of its linked data is set, and then
 *   advances it with func_131BF0.
 * Evidence: The objects are 0x80 bytes apart, with the array at 0x0C and the
 *   count at 0x30 of the class record. func_131BF0 advances a looping phase
 *   and an angle. The kind of object is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x131B70; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x131B70 */
extern void func_06F008(char *object, int a1);
extern void func_131BF0(char *object);

void func_131B70(char *object)
{
    char *rec;
    char *end;

    rec = *(char **)(object + 0xC);
    end = rec + *(int *)(object + 0x30) * 0x80;
    while (rec != end) {
        if (*(int *)(rec + 0x64) & 1) {
            if (*(int *)(*(char **)(rec + 0x58) + 0xA4) & 1) {
                func_06F008(rec, 1);
            }
            func_131BF0(rec);
        }
        rec += 0x80;
    }
}
