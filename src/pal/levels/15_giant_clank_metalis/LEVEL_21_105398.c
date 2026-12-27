/* RAC5 role
 * Symbol: func_105398
 * Name: ResetLauncherSlot
 * Kind: descriptive
 * Subsystem: Moby / Launcher state
 * Confidence: medium
 * Behavior: Sets the selected slot's time to 1/25 second and resets its corresponding
 *   sample record.
 * Evidence: func_1053D8 supplies the index. It selects an eight-byte timing entry and a
 *   separate twenty-byte record for the reset helper.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x1065C8
 */
void func_104CA0(void *p);

void func_105398(char *a0, int a1)
{
    *(float *)((char *)a0 + (a1 << 3) + 0x3FC) = (1.0f / 25.0f);
    func_104CA0((char *)a0 + (a1 * 20 + 0x408));
}
