/* RAC5 role
 * Symbol: func_136178
 * Name: StartCrankBoltRise
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Switches the bolt to state 3 and sets its child mode to 2. Restarts the
 *   8.3335-frame timer only when the linked flag is clear.
 * Evidence: UpdatePowerCellSpawner calls this after its timer check. The BoltCrankBoltMP
 *   update dispatches state 3 to func_1365E8.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x137410
 */
void func_136178(char *object)
{
    char *other = *(char **)(object + 0x54);
    char *child = *(char **)(object + 0x58);

    *(unsigned char *)(object + 0x45) = 3;
    if (*(unsigned char *)other == 0)
        *(float *)(object + 0x70) = 8.3335f;
    *(int *)(child + 0x28) = 2;
}
