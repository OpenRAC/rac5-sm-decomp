/* RAC5 role
 * Symbol: func_04ABF8
 * Name: UpdateSlide
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Runs the slide of the player for one frame by calling
 *   func_04AD28 with the player.
 * Evidence: func_04AD28 moves the player along a path object and back into
 *   the normal mode. LEVEL_01:0x042078, the state function of the player,
 *   calls this function for one of its states.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x04ABF8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x04ABF8 */
extern void func_04AD28(void *player);

void func_04ABF8(void *player) {
    func_04AD28(player);
}
