/* RAC5 role
 * Symbol: func_0E98D0
 * Name: CountKillByObject
 * Kind: descriptive
 * Subsystem: Multiplayer / Score
 * Confidence: medium
 * Behavior: Counts a kill that was made with an object. It takes the class
 *   key of the object, or 0 without one, and hands the two players, the key
 *   and the last argument on.
 * Evidence: func_0E9900 updates the score tables for the two players and the
 *   key. The key is read from the model of the object at 0x24, as in other
 *   class tests. The last argument is only handed on.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E98D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E98D0 */
extern void func_0E9900(void *, void *, int, int extra);

void func_0E98D0(void *a, void *b, char *record, int c)
{
    int value = record == 0 ? 0 :
        *(int *)(*(char **)(record + 0x40) + 0x24);
    func_0E9900(a, b, value, c);
}
