/* RAC5 role
 * Symbol: func_113B38
 * Name: ChooseSpawnSlot
 * Kind: descriptive
 * Subsystem: Multiplayer / Spawn
 * Confidence: medium
 * Behavior: Chooses the spawn slot of a player. The first search looks for a
 *   slot of the player; when it reports that there is none, the second search
 *   is used. Returns the slot number.
 * Evidence: func_113768 picks a usable slot at random, or one far away from
 *   the other players, and func_113970 picks one at random or the one farthest
 *   from two objects. LEVEL_16:0x114010 stores the result when it enters a
 *   player in the table. The constant -0x5431300 is the value for no slot.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x113B38; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x113B38 */
extern int func_113768(void *record);
extern int func_113970(void *record);

int func_113B38(void *record)
{
    int r = func_113768(record);

    if (r == -0x5431300)
        r = func_113970(record);
    return r;
}
