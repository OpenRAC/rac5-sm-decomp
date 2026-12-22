/* RAC5 role
 * Symbol: func_132518
 * Name: UpdateObjectPool
 * Kind: inferred
 * Subsystem: Multiplayer / Object pool
 * Confidence: medium
 * Behavior: Goes through the objects of a pool. For every active one it
 *   shuts the object down when flag 1 of its linked data is set, and then
 *   advances it with func_132598.
 * Evidence: The objects are 0x80 bytes apart, with the array at 0x0C and the
 *   count at 0x30 of the class record. func_132598 advances a looping phase
 *   and an angle. The kind of object is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x132518; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x132518 */
extern void func_06FF78(char *object, int a1);
extern void func_132598(char *object);

void func_132518(char *object)
{
    char *rec;
    char *end;

    rec = *(char **)(object + 0xC);
    end = rec + *(int *)(object + 0x30) * 0x80;
    while (rec != end) {
        if (*(int *)(rec + 0x64) & 1) {
            if (*(int *)(*(char **)(rec + 0x58) + 0xA4) & 1) {
                func_06FF78(rec, 1);
            }
            func_132598(rec);
        }
        rec += 0x80;
    }
}
