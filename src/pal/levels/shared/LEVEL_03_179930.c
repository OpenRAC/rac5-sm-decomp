/* RAC5 role
 * Symbol: func_179930
 * Name: SetGrindRailStep
 * Kind: descriptive
 * Subsystem: Moby / Grind rail
 * Confidence: medium
 * Behavior: Sets the linked rail record to a negative step of 0.08 per update.
 * Evidence: UpdateGrindRail calls this setter. The value is minus two divided by 25,
 *   but the axis is unclear.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x17ACB8
 */
void func_179930(void *a0)
{
    int *p = *(int **)((char *)a0 + 0x58);
    *(float *)((char *)p + 0x28) = -(2.0f / 25.0f);
}
