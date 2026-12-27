/* RAC5 role
 * Symbol: func_0292A0
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_029128 decrements D_001E3814 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x029398
 */
extern int D_001E3814;

void func_0292A0(void *p)
{
    if (p != 0) {
        D_001E3814 = 125;
    }
}
