/* RAC5 role
 * Symbol: func_1A01B0
 * Name: PickShockSoldierState
 * Kind: descriptive
 * Subsystem: Inside Clank / Shock soldier
 * Confidence: medium
 * Behavior: Chooses the next state of a shock soldier: 6 when the behavior
 *   flag of its settings is set and its record byte at 0xAD is zero, otherwise
 *   10.
 * Evidence: LEVEL_09:0x19EDF0, the update of the soldier, passes the result
 *   to the function that changes the state. What the record byte means is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1A01B0; one complete USA placement
 */

/* LEVEL_09.REL:0x1A01B0 */
unsigned char func_1A01B0(char *object)
{
    char *second;
    second = *(char **)(object + 0x58);
    if (*(unsigned char *)(*(char **)(object + 0x54) + 0x44) == 0)
        return 10;
    return *(unsigned char *)(second + 0xAD) == 0 ? 6 : 10;
}
