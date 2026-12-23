/* RAC5 role
 * Symbol: func_027C28
 * Name: AttachPlayerChannels
 * Kind: descriptive
 * Subsystem: Player / Animation
 * Confidence: high
 * Behavior: Adds three animation channels of a player record to an animator.
 * Evidence: func_0886E8 appends a channel to the list of an animator, which
 *   holds up to nine. LEVEL_01:0x03A5A8, which connects a new character object
 *   to the player, calls it for both channel records with the animator of the
 *   object.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x027C28; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x027C28 */
extern int func_0886E8(void *, void *);

void func_027C28(char *record, void *animator)
{
    func_0886E8(animator, record + 0xf0);
    func_0886E8(animator, record + 0x134);
    func_0886E8(animator, record + 0x178);
}
