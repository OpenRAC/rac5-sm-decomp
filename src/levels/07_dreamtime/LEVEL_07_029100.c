/* RAC5 role
 * Symbol: func_029100
 * Name: AttachPlayerChannels
 * Kind: descriptive
 * Subsystem: Player / Animation
 * Confidence: high
 * Behavior: Adds three animation channels of a player record to an animator.
 * Evidence: func_08DE00 appends a channel to the list of an animator, which
 *   holds up to nine. LEVEL_01:0x03A5A8, which connects a new character object
 *   to the player, calls it for both channel records with the animator of the
 *   object.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x029100; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x029100 */
extern int func_08DE00(void *, void *);

void func_029100(char *record, void *animator)
{
    func_08DE00(animator, record + 0xf0);
    func_08DE00(animator, record + 0x134);
    func_08DE00(animator, record + 0x178);
}
