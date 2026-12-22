/* RAC5 role
 * Symbol: DRAW_EndUpdate__Fv
 * Name: DRAW_EndUpdate
 * Kind: recovered
 * Subsystem: Graphics / Display
 * Confidence: high
 * Behavior: Clears the current material of the single draw context at the end of
 *   a draw frame.
 * Evidence: The boot symbol table names this address. DRAW_BeginUpdate__Fv sets
 *   the same word to all ones, an unsigned value.
 * Scope: SCUS_976.15, BOOT 0x01E78A08, one placement
 */
extern unsigned int g_draw_currentMaterial[];

void DRAW_EndUpdate__Fv(void) {
    int i = 0;
    do {
        g_draw_currentMaterial[i] = 0;
        i++;
    } while (i == 0);
}
