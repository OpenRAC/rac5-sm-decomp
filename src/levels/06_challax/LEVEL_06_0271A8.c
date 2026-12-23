/* RAC5 role
 * Symbol: func_0271A8
 * Name: AttachPlayerChannels
 * Kind: descriptive
 * Subsystem: Player / Animation
 * Confidence: high
 * Behavior: Adds three animation channels of a player record to an animator.
 * Evidence: func_084BE0 appends a channel to the list of an animator, which
 *   holds up to nine. LEVEL_01:0x03A5A8, which connects a new character object
 *   to the player, calls it for both channel records with the animator of the
 *   object.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0271A8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0271A8 */
extern int func_084BE0(void *, void *);

void func_0271A8(char *record, void *animator)
{
    func_084BE0(animator, record + 0xf0);
    func_084BE0(animator, record + 0x134);
    func_084BE0(animator, record + 0x178);
}
