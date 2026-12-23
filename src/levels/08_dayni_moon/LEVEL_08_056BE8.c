/* RAC5 role
 * Symbol: func_056BE8
 * Name: UpdateSlide
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Runs the slide of the player for one frame by calling
 *   func_056D18 with the player.
 * Evidence: func_056D18 moves the player along a path object and back into
 *   the normal mode. LEVEL_01:0x042078, the state function of the player,
 *   calls this function for one of its states.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x056BE8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x056BE8 */
extern void func_056D18(void *player);

void func_056BE8(void *player) {
    func_056D18(player);
}
