/* RAC5 role
 * Symbol: func_17A768
 * Name: PickShockSoldierState
 * Kind: descriptive
 * Subsystem: Multiplayer 3 / Shock soldier
 * Confidence: medium
 * Behavior: Chooses the next state of a shock soldier: 8 when the behavior
 *   flag of its settings is set and its record byte at 0xAF is zero, otherwise
 *   12.
 * Evidence: LEVEL_18:0x179450, the update of the soldier, passes the result
 *   to the function that changes the state. What the record byte means is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x17A768; one complete USA placement
 */

/* LEVEL_18.REL:0x17A768 */
unsigned char func_17A768(char *object)
{
    char *child;

    child = *(char **)(object + 0x58);
    if (*(unsigned char *)(*(char **)(object + 0x54) + 0x34) == 0) {
        return 12;
    }
    return *(unsigned char *)(child + 0xAF) == 0 ? 8 : 12;
}
