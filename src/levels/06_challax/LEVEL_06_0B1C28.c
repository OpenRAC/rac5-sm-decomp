/* RAC5 role
 * Symbol: func_0B1C28
 * Name: SetHeroHealthDisplay
 * Kind: inferred
 * Subsystem: HUD / Health
 * Confidence: medium
 * Behavior: Stores the given value in slot 0 of the health display.
 * Evidence: func_0B1C10 stores the value in the float table of the slots.
 *   LEVEL_06:0x182698 calls this function with the health of the hero after it
 *   has lowered it.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0B1C28; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0B1C28 */
extern void func_0B1C10(int index, float value);

void func_0B1C28(float value)
{
    func_0B1C10(0, value);
}
