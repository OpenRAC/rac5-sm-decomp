/* RAC5 role
 * Symbol: func_01EBF4B0
 * Name: CloseDiscFile
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Closes a disc file by releasing its handle. Returns 0, or -9 for
 *   a bad or unused handle.
 * Evidence: cdvddrvRegisterDevice stores this address in the close slot of
 *   the disc driver. The body only calls func_01EBECE8, which clears the used
 *   mark of one of the eight handles.
 * Scope: SCUS_976.15, BOOT 0x01EBF4B0, one placement
 */

/* USA boot 0x01EBF4B0, 28 bytes. */
extern int func_01EBECE8(unsigned int index);

int func_01EBF4B0(int fd)
{
    return func_01EBECE8(fd);
}
