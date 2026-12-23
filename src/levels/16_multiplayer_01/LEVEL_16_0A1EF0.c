/* RAC5 role
 * Symbol: func_0A1EF0
 * Name: ResetSplitScreenSlot
 * Kind: inferred
 * Subsystem: Multiplayer / Screen slots
 * Confidence: low
 * Behavior: Resets the display slot of one player.
 * Evidence: func_0A2450 resets the fields of a slot with the given number.
 *   LEVEL_16:0x1775D8 calls this function for the players 0 and 1. What the
 *   slot shows is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A1EF0; one complete USA placement
 */

/* LEVEL_16.REL:0x0A1EF0 */
void func_0A2450(int index);

void func_0A1EF0(int index)
{
    func_0A2450(index);
}
