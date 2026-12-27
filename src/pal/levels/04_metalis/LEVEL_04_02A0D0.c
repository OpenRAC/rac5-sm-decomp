/* RAC5 role
 * Symbol: func_02A0D0
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_029F58 decrements D_0020D614 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x02A1C8
 */
extern int D_0020D614;

void func_02A0D0(void *p)
{
    if (p != 0) {
        D_0020D614 = 125;
    }
}
