/* RAC5 role
 * Symbol: func_190928
 * Name: IsPlayerInTalkVolume
 * Kind: descriptive
 * Subsystem: Characters / Luna
 * Confidence: high
 * Behavior: Returns 1 when the player stands inside the first trigger volume
 *   of the character, otherwise 0.
 * Evidence: func_01A490 tests the position of the player against a volume.
 *   LEVEL_01:0x18E1F8, the update of the Luna character, calls it to decide
 *   whether she starts her next behavior.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x190928; one complete USA placement
 */

/* LEVEL_01.REL:0x190928 */
extern int func_01A490(int a0);

int func_190928(char *item)
{
    return func_01A490(**(int **)(item + 0x54));
}
