/* RAC5 role
 * Symbol: func_02ABA0
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_02AA28 decrements D_0023D014 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x02AC98
 */
extern int D_0023D014;

void func_02ABA0(void *p)
{
    if (p != 0) {
        D_0023D014 = 125;
    }
}
