/* RAC5 role
 * Symbol: func_04E180
 * Name: UpdateSlide
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Runs the slide of the player for one frame by calling
 *   func_04E2B0 with the player.
 * Evidence: func_04E2B0 moves the player along a path object and back into
 *   the normal mode. LEVEL_01:0x042078, the state function of the player,
 *   calls this function for one of its states.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x04E180; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x04E180 */
extern void func_04E2B0(void *player);

void func_04E180(void *player) {
    func_04E2B0(player);
}
