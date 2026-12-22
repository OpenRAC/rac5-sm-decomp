/* RAC5 role
 * Symbol: func_0A23B8
 * Name: PlayHelpVoice
 * Kind: descriptive
 * Subsystem: User interface / Help messages
 * Confidence: high
 * Behavior: Shows a help message with its voice line in slot 0: passes the
 *   voice, the message id and the display time to func_0A2180 and returns its
 *   result.
 * Evidence: func_0A2180 shows a message only the first time its id is
 *   requested; it returns 0 when the message was already shown and 1
 *   otherwise. The callers pass 0xFFFFFFFF as time to use the length of the
 *   text.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A23B8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0A23B8 */
extern int func_0A2180(unsigned int slot, char *line, int index, unsigned int flags);

int func_0A23B8(char *line, int index, unsigned int flags)
{
    return func_0A2180(0, line, index, flags);
}
