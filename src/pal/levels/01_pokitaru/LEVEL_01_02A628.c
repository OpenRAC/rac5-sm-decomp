/* RAC5 role
 * Symbol: func_02A628
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_02A4B0 decrements D_001F4494 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x02A720
 */
extern int D_001F4494;

void func_02A628(void *p)
{
    if (p != 0) {
        D_001F4494 = 125;
    }
}
