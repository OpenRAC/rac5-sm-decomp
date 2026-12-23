/* RAC5 role
 * Symbol: func_053290
 * Name: UpdateSlide
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Runs the slide of the player for one frame by calling
 *   func_0533C0 with the player.
 * Evidence: func_0533C0 moves the player along a path object and back into
 *   the normal mode. LEVEL_01:0x042078, the state function of the player,
 *   calls this function for one of its states.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x053290; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x053290 */
extern void func_0533C0(void *player);

void func_053290(void *player) {
    func_0533C0(player);
}
