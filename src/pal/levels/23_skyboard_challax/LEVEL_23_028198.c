/* RAC5 role
 * Symbol: func_028198
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_028020 decrements D_001C7894 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x028230
 */
extern int D_001C7894;

void func_028198(void *p)
{
    if (p != 0) {
        D_001C7894 = 125;
    }
}
