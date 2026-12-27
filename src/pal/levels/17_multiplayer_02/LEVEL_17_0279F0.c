/* RAC5 role
 * Symbol: func_0279F0
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_027878 decrements D_001955C4 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x027AB8
 */
extern int D_001955C4;

void func_0279F0(void *p)
{
    if (p != 0) {
        D_001955C4 = 125;
    }
}
