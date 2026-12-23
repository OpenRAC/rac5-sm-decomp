/* RAC5 role
 * Symbol: func_04AA10
 * Name: UpdateSlide
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Runs the slide of the player for one frame by calling
 *   func_04AB40 with the player.
 * Evidence: func_04AB40 moves the player along a path object and back into
 *   the normal mode. LEVEL_01:0x042078, the state function of the player,
 *   calls this function for one of its states.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x04AA10; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x04AA10 */
extern void func_04AB40(void *player);

void func_04AA10(void *player) {
    func_04AB40(player);
}
