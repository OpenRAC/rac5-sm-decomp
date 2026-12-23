/* RAC5 role
 * Symbol: func_0470C8
 * Name: UpdateSlide
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Runs the slide of the player for one frame by calling
 *   func_0471F8 with the player.
 * Evidence: func_0471F8 moves the player along a path object and back into
 *   the normal mode. LEVEL_01:0x042078, the state function of the player,
 *   calls this function for one of its states.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0470C8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0470C8 */
extern void func_0471F8(void *player);

void func_0470C8(void *player) {
    func_0471F8(player);
}
