/* RAC5 role
 * Symbol: func_050188
 * Name: UpdateSlide
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Runs the slide of the player for one frame by calling
 *   func_0502B8 with the player.
 * Evidence: func_0502B8 moves the player along a path object and back into
 *   the normal mode. LEVEL_01:0x042078, the state function of the player,
 *   calls this function for one of its states.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x050188; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x050188 */
extern void func_0502B8(void *player);

void func_050188(void *player) {
    func_0502B8(player);
}
