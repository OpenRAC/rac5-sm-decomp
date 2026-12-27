/* RAC5 role
 * Symbol: func_028070
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_027EF8 decrements D_001A1FC4 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x028138
 */
extern int D_001A1FC4;

void func_028070(void *p)
{
    if (p != 0) {
        D_001A1FC4 = 125;
    }
}
