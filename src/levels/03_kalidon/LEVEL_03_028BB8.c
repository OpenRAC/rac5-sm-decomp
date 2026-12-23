/* RAC5 role
 * Symbol: func_028BB8
 * Name: AttachPlayerChannels
 * Kind: descriptive
 * Subsystem: Player / Animation
 * Confidence: high
 * Behavior: Adds three animation channels of a player record to an animator.
 * Evidence: func_08BBC0 appends a channel to the list of an animator, which
 *   holds up to nine. LEVEL_01:0x03A5A8, which connects a new character object
 *   to the player, calls it for both channel records with the animator of the
 *   object.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x028BB8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x028BB8 */
extern int func_08BBC0(void *, void *);

void func_028BB8(char *record, void *animator)
{
    func_08BBC0(animator, record + 0xf0);
    func_08BBC0(animator, record + 0x134);
    func_08BBC0(animator, record + 0x178);
}
