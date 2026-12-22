/* RAC5 role
 * Symbol: func_094278
 * Name: PlayHelpVoice
 * Kind: descriptive
 * Subsystem: User interface / Help messages
 * Confidence: high
 * Behavior: Shows a help message with its voice line in slot 0: passes the
 *   voice, the message id and the display time to func_094038 and returns its
 *   result.
 * Evidence: func_094038 shows a message only the first time its id is
 *   requested; it returns 0 when the message was already shown and 1
 *   otherwise. The callers pass 0xFFFFFFFF as time to use the length of the
 *   text.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x094278, LEVEL_21.REL + 0x094278; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x094278 */
extern int func_094038(unsigned int slot, char *line, int index, unsigned int flags);

int func_094278(char *line, int index, unsigned int flags)
{
    return func_094038(0, line, index, flags);
}
