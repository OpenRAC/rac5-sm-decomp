/* RAC5 role
 * Symbol: func_115528
 * Name: ChooseSpawnSlot
 * Kind: descriptive
 * Subsystem: Multiplayer / Spawn
 * Confidence: medium
 * Behavior: Chooses the spawn slot of a player. The first search looks for a
 *   slot of the player; when it reports that there is none, the second search
 *   is used. Returns the slot number.
 * Evidence: func_115158 picks a usable slot at random, or one far away from
 *   the other players, and func_115360 picks one at random or the one farthest
 *   from two objects. LEVEL_16:0x114010 stores the result when it enters a
 *   player in the table. The constant -0x5431300 is the value for no slot.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x115528; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x115528 */
extern int func_115158(void *record);
extern int func_115360(void *record);

int func_115528(void *record)
{
    int r = func_115158(record);

    if (r == -0x5431300)
        r = func_115360(record);
    return r;
}
