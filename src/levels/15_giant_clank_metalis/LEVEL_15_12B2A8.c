/* RAC5 role
 * Symbol: func_12B2A8
 * Name: RelinkVoiceOwner
 * Kind: inferred
 * Subsystem: Sound / Voices
 * Confidence: medium
 * Behavior: After a voice link was moved in memory, stores its new address
 *   in the voice that it refers to. Does nothing when the link is empty. The
 *   second argument is not read.
 * Evidence: The first word of the link is the voice and the voice keeps the
 *   address of its link at 0x10. The caller copies the last particle over a
 *   removed one and then passes the new and the old link.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x12B2A8, LEVEL_21.REL + 0x12B2A8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x12B2A8 */
void func_12B2A8(char *node, char *unused)
{
    char *next = *(char **)node;
    if (next != 0)
        *(char **)(next + 0x10) = node;
}
