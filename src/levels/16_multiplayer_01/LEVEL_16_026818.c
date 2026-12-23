/* RAC5 role
 * Symbol: func_026818
 * Name: AttachPlayerChannels
 * Kind: descriptive
 * Subsystem: Player / Animation
 * Confidence: high
 * Behavior: Adds three animation channels of a player record to an animator.
 * Evidence: func_07D348 appends a channel to the list of an animator, which
 *   holds up to nine. LEVEL_01:0x03A5A8, which connects a new character object
 *   to the player, calls it for both channel records with the animator of the
 *   object.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x026818; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x026818 */
extern int func_07D348(void *, void *);

void func_026818(char *record, void *animator)
{
    func_07D348(animator, record + 0xf0);
    func_07D348(animator, record + 0x134);
    func_07D348(animator, record + 0x178);
}
