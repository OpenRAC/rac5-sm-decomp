/* RAC5 role
 * Symbol: func_04F4A8
 * Name: UpdateSlide
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Runs the slide of the player for one frame by calling
 *   func_04F5D8 with the player.
 * Evidence: func_04F5D8 moves the player along a path object and back into
 *   the normal mode. LEVEL_01:0x042078, the state function of the player,
 *   calls this function for one of its states.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x04F4A8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x04F4A8 */
extern void func_04F5D8(void *player);

void func_04F4A8(void *player) {
    func_04F5D8(player);
}
