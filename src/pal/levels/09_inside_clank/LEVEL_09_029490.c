/* RAC5 role
 * Symbol: func_029490
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_029318 decrements D_001DE294 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x029588
 */
extern int D_001DE294;

void func_029490(void *p)
{
    if (p != 0) {
        D_001DE294 = 125;
    }
}
