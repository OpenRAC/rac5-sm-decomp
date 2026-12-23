/* RAC5 role
 * Symbol: func_116730
 * Name: CountKillByObject
 * Kind: descriptive
 * Subsystem: Multiplayer / Score
 * Confidence: medium
 * Behavior: Counts a kill that was made with an object. It takes the class
 *   key of the object, or 0 without one, and hands the two players, the key
 *   and the last argument on.
 * Evidence: func_116760 updates the score tables for the two players and the
 *   key. The key is read from the model of the object at 0x24, as in other
 *   class tests. The last argument is only handed on.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x116730; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x116730 */
extern void func_116760(void *, void *, int, int extra);

void func_116730(void *a, void *b, char *record, int c)
{
    int value = record == 0 ? 0 :
        *(int *)(*(char **)(record + 0x40) + 0x24);
    func_116760(a, b, value, c);
}
