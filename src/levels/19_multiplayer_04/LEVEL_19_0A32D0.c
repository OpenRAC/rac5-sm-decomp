/* RAC5 role
 * Symbol: func_0A32D0
 * Name: IsFirstCountdownRunning
 * Kind: descriptive
 * Subsystem: HUD / Slots
 * Confidence: medium
 * Behavior: Returns 1 while the countdown of slot 0 is not zero, otherwise
 *   0.
 * Evidence: func_0A32F0 tests the first word of a three-word slot, and its
 *   result is returned unchanged. LEVEL_01:0x0B4AE0 counts the same word of
 *   its slots down in each frame. LEVEL_16:0x11D670 lowers a shared level
 *   while this function or its neighbour at 0x0A4BB8 returns 1.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0A32D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0A32D0 */
extern int func_0A32F0(int value);

int func_0A32D0(void) {
    return func_0A32F0(0);
}
