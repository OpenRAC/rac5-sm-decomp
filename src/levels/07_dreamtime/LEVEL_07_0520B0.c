/* RAC5 role
 * Symbol: func_0520B0
 * Name: UpdateSlide
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Runs the slide of the player for one frame by calling
 *   func_0521E0 with the player.
 * Evidence: func_0521E0 moves the player along a path object and back into
 *   the normal mode. LEVEL_01:0x042078, the state function of the player,
 *   calls this function for one of its states.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0520B0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0520B0 */
extern void func_0521E0(void *player);

void func_0520B0(void *player) {
    func_0521E0(player);
}
