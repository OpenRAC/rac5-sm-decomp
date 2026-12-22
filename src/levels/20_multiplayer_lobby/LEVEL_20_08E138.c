/* RAC5 role
 * Symbol: func_08E138
 * Name: IsFirstCountdownRunning
 * Kind: descriptive
 * Subsystem: HUD / Slots
 * Confidence: medium
 * Behavior: Returns 1 while the countdown of slot 0 is not zero, otherwise
 *   0.
 * Evidence: func_08E158 tests the first word of a three-word slot, and its
 *   result is returned unchanged. LEVEL_01:0x0B4AE0 counts the same word of
 *   its slots down in each frame. LEVEL_16:0x11D670 lowers a shared level
 *   while this function or its neighbour at 0x0A4BB8 returns 1.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x08E138; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x08E138 */
extern int func_08E158(int value);

int func_08E138(void) {
    return func_08E158(0);
}
