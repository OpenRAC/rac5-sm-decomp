/* RAC5 role
 * Symbol: func_027620
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_0274A8 decrements D_001A3444 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0276E8
 */
extern int D_001A3444;

void func_027620(void *p)
{
    if (p != 0) {
        D_001A3444 = 125;
    }
}
