/* RAC5 role
 * Symbol: func_028B98
 * Name: AttachPlayerChannels
 * Kind: descriptive
 * Subsystem: Player / Animation
 * Confidence: high
 * Behavior: Adds three animation channels of a player record to an animator.
 * Evidence: func_08C100 appends a channel to the list of an animator, which
 *   holds up to nine. LEVEL_01:0x03A5A8, which connects a new character object
 *   to the player, calls it for both channel records with the animator of the
 *   object.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x028B98; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x028B98 */
extern int func_08C100(void *, void *);

void func_028B98(char *record, void *animator)
{
    func_08C100(animator, record + 0xf0);
    func_08C100(animator, record + 0x134);
    func_08C100(animator, record + 0x178);
}
