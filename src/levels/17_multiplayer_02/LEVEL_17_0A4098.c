/* RAC5 role
 * Symbol: func_0A4098
 * Name: IsFirstSlotFlagSet
 * Kind: descriptive
 * Subsystem: HUD / Slots
 * Confidence: medium
 * Behavior: Returns 1 when the flag of slot 0 is set, otherwise 0.
 * Evidence: func_0A4078 makes the test for a slot number, and its result is
 *   returned unchanged. LEVEL_16:0x0A4BD8 fills the flag, a value and a float
 *   of a slot. LEVEL_16:0x11D670 lowers a shared level while this function or
 *   its neighbour at 0x0A3A58 returns 1. What the slots show on the screen is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A4098; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A4098 */
extern int func_0A4078(int value);

int func_0A4098(void) {
    return func_0A4078(0);
}
