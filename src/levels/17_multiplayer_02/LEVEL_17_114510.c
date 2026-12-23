/* RAC5 role
 * Symbol: func_114510
 * Name: ChooseSpawnSlot
 * Kind: descriptive
 * Subsystem: Multiplayer / Spawn
 * Confidence: medium
 * Behavior: Chooses the spawn slot of a player. The first search looks for a
 *   slot of the player; when it reports that there is none, the second search
 *   is used. Returns the slot number.
 * Evidence: func_114140 picks a usable slot at random, or one far away from
 *   the other players, and func_114348 picks one at random or the one farthest
 *   from two objects. LEVEL_16:0x114010 stores the result when it enters a
 *   player in the table. The constant -0x5431300 is the value for no slot.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x114510; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x114510 */
extern int func_114140(void *record);
extern int func_114348(void *record);

int func_114510(void *record)
{
    int r = func_114140(record);

    if (r == -0x5431300)
        r = func_114348(record);
    return r;
}
