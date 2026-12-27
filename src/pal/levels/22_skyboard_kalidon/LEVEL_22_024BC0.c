/* RAC5 role
 * Symbol: func_024BC0
 * Name: ResetWeaponTimer
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Give the random weapon selection another 125 ticks, or five seconds, when the
 *   argument is non-null.
 * Evidence: func_024A48 decrements D_00153814 before choosing a weapon and reloads it
 *   with the same interval.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x024C58
 */
extern int D_00153814;

void func_024BC0(void *p)
{
    if (p != 0) {
        D_00153814 = 125;
    }
}
