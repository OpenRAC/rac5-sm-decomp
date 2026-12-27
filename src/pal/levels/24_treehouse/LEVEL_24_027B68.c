/* RAC5 role
 * Symbol: func_027B68
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_0279F0 decrements D_001C5114 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x027C00
 */
extern int D_001C5114;

void func_027B68(void *p)
{
    if (p != 0) {
        D_001C5114 = 125;
    }
}
