/* RAC5 role
 * Symbol: func_042B60
 * Name: UpdateSlide
 * Kind: descriptive
 * Subsystem: Player / Slide
 * Confidence: high
 * Behavior: Runs the slide of the player for one frame by calling
 *   func_042C90 with the player.
 * Evidence: func_042C90 moves the player along a path object and back into
 *   the normal mode. LEVEL_01:0x042078, the state function of the player,
 *   calls this function for one of its states.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x042B60, LEVEL_21.REL + 0x042B60; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x042B60 */
extern void func_042C90(void *player);

void func_042B60(void *player) {
    func_042C90(player);
}
