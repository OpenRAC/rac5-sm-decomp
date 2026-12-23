/* RAC5 role
 * Symbol: func_0567F8
 * Name: UpdateSlide
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Runs the slide of the player for one frame by calling
 *   func_056928 with the player.
 * Evidence: func_056928 moves the player along a path object and back into
 *   the normal mode. LEVEL_01:0x042078, the state function of the player,
 *   calls this function for one of its states.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0567F8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0567F8 */
extern void func_056928(void *player);

void func_0567F8(void *player) {
    func_056928(player);
}
