/* RAC5 role
 * Symbol: func_027C18
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_027AA0 decrements D_001A3144 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x027CE0
 */
extern int D_001A3144;

void func_027C18(void *p)
{
    if (p != 0) {
        D_001A3144 = 125;
    }
}
