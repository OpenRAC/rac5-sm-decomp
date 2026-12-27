/* RAC5 role
 * Symbol: func_02A400
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_02A288 decrements D_001FD494 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x02A4F8
 */
extern int D_001FD494;

void func_02A400(void *p)
{
    if (p != 0) {
        D_001FD494 = 125;
    }
}
