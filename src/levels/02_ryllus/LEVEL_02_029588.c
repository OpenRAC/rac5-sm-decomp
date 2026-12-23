/* RAC5 role
 * Symbol: func_029588
 * Name: AttachPlayerChannels
 * Kind: descriptive
 * Subsystem: Player / Animation
 * Confidence: high
 * Behavior: Adds three animation channels of a player record to an animator.
 * Evidence: func_092660 appends a channel to the list of an animator, which
 *   holds up to nine. LEVEL_01:0x03A5A8, which connects a new character object
 *   to the player, calls it for both channel records with the animator of the
 *   object.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x029588; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x029588 */
extern int func_092660(void *, void *);

void func_029588(char *record, void *animator)
{
    func_092660(animator, record + 0xf0);
    func_092660(animator, record + 0x134);
    func_092660(animator, record + 0x178);
}
