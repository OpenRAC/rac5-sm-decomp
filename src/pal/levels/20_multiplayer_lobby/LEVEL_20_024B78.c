/* RAC5 role
 * Symbol: func_024B78
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_024A00 decrements D_001046A4 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x024BE0
 */
extern int D_001046A4;

void func_024B78(void *p)
{
    if (p != 0) {
        D_001046A4 = 125;
    }
}
