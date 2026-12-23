/* RAC5 role
 * Symbol: func_027A38
 * Name: AttachPlayerChannels
 * Kind: descriptive
 * Subsystem: Player / Animation
 * Confidence: high
 * Behavior: Adds three animation channels of a player record to an animator.
 * Evidence: func_089688 appends a channel to the list of an animator, which
 *   holds up to nine. LEVEL_01:0x03A5A8, which connects a new character object
 *   to the player, calls it for both channel records with the animator of the
 *   object.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x027A38; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x027A38 */
extern int func_089688(void *, void *);

void func_027A38(char *record, void *animator)
{
    func_089688(animator, record + 0xf0);
    func_089688(animator, record + 0x134);
    func_089688(animator, record + 0x178);
}
