/* RAC5 role
 * Symbol: func_1E65680
 * Name: EmptyPathHook
 * Kind: descriptive
 * Subsystem: File I/O / Path names
 * Confidence: high
 * Behavior: Does nothing with the path and returns.
 * Evidence: UMD_ExpandFilename__FPcUiPCcb calls this body three times with the
 *   path buffer. Its original purpose is unknown.
 * Scope: SCUS_976.15, BOOT 0x01E65680, one placement
 */

/* USA boot 0x01E65680, 8 bytes. Empty leaf; the parameter follows the accepted
 * caller.
 */
void func_1E65680(char *path)
{
}
