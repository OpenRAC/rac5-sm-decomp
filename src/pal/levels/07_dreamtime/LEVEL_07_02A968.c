/* RAC5 role
 * Symbol: func_02A968
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_02A7F0 decrements D_00208794 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x02AA60
 */
extern int D_00208794;

void func_02A968(void *p)
{
    if (p != 0) {
        D_00208794 = 125;
    }
}
