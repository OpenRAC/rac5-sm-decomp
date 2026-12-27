/* RAC5 role
 * Symbol: func_023E00
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_023C88 decrements D_00149114 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x023E68
 */
extern int D_00149114;

void func_023E00(void *p)
{
    if (p != 0) {
        D_00149114 = 125;
    }
}
