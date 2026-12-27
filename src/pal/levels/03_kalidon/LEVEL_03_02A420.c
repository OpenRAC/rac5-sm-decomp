/* RAC5 role
 * Symbol: func_02A420
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_02A2A8 decrements D_0020CB14 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x02A518
 */
extern int D_0020CB14;

void func_02A420(void *p)
{
    if (p != 0) {
        D_0020CB14 = 125;
    }
}
