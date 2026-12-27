/* RAC5 role
 * Symbol: func_1B6330
 * Name: ActivateBeeMineHive
 * Kind: descriptive
 * Subsystem: Weapons / Bee Mine Glove
 * Confidence: high
 * Behavior: Switches the hive to state two and sets its timer to 10.
 * Evidence: UpdateBeeMine passes the hive immediately after positioning it and then
 *   advances the mine to state four.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1B77E0
 */
void func_1B6330(char *a0)
{
    *(char *)(a0 + 0x45) = 2;
    *(float *)(a0 + 0x70) = 10.0f;
}
