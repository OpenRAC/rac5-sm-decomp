/* RAC5 role
 * Symbol: func_0477B0
 * Name: SetPlayerInputDelay
 * Kind: inferred
 * Subsystem: Player / Input
 * Confidence: medium
 * Behavior: Set the player's counter to 12 after a dialog response.
 * Evidence: func_0B4EE8 calls func_0477C0 on either answer and that wrapper passes
 *   D_00235140 here. The field changes from 15 to 12 in PAL. Its effect on input is
 *   inferred.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0478F8
 */
void func_0477B0(char *object)
{
    *(int *)(object + 0xF0) = 12;
}
