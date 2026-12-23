/* RAC5 role
 * Symbol: func_01EC7450
 * Name: ReadEndOfString
 * Kind: descriptive
 * Subsystem: C library / Input and output
 * Confidence: high
 * Behavior: Read function of a stream on a string: always returns 0, there
 *   is never more input.
 * Evidence: Sscanf stores the address of this body in the stream that it
 *   builds. The three parameters follow the read functions of the other
 *   streams; none is read.
 * Scope: SCUS_976.15, BOOT 0x01EC7450, one placement
 */

/* USA boot 0x01EC7450, 8 bytes. */
int func_01EC7450(void *cookie, char *buffer, int size)
{
    return 0;
}
