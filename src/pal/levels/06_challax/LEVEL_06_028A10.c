/* RAC5 role
 * Symbol: func_028A10
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_028898 decrements D_001E3394 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x028B08
 */
extern int D_001E3394;

void func_028A10(void *p)
{
    if (p != 0) {
        D_001E3394 = 125;
    }
}
