/* RAC5 role
 * Symbol: func_02ADF0
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_02AC78 decrements D_00209114 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x02AEE8
 */
extern int D_00209114;

void func_02ADF0(void *p)
{
    if (p != 0) {
        D_00209114 = 125;
    }
}
