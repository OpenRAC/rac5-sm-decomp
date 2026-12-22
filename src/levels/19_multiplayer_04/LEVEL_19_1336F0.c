/* RAC5 role
 * Symbol: func_1336F0
 * Name: UpdateObjectPool
 * Kind: inferred
 * Subsystem: Multiplayer / Object pool
 * Confidence: medium
 * Behavior: Goes through the objects of a pool. For every active one it
 *   shuts the object down when flag 1 of its linked data is set, and then
 *   advances it with func_133770.
 * Evidence: The objects are 0x80 bytes apart, with the array at 0x0C and the
 *   count at 0x30 of the class record. func_133770 advances a looping phase
 *   and an angle. The kind of object is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1336F0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1336F0 */
extern void func_06F9A8(char *object, int a1);
extern void func_133770(char *object);

void func_1336F0(char *object)
{
    char *rec;
    char *end;

    rec = *(char **)(object + 0xC);
    end = rec + *(int *)(object + 0x30) * 0x80;
    while (rec != end) {
        if (*(int *)(rec + 0x64) & 1) {
            if (*(int *)(*(char **)(rec + 0x58) + 0xA4) & 1) {
                func_06F9A8(rec, 1);
            }
            func_133770(rec);
        }
        rec += 0x80;
    }
}
