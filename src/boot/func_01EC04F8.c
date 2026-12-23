/* RAC5 role
 * Symbol: func_01EC04F8
 * Name: CloseCardDirectory
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Closes a memory card directory by releasing its handle. Returns
 *   0, or -9 for a bad or unused handle.
 * Evidence: mcdrvRegisterDevices stores this address in the directory close
 *   slot of the memory card driver. The body only calls func_01EBFD48.
 * Scope: SCUS_976.15, BOOT 0x01EC04F8, one placement
 */

/* USA boot 0x01EC04F8, 28 bytes. */
extern int func_01EBFD48(unsigned int index);

int func_01EC04F8(int fd)
{
    return func_01EBFD48(fd);
}
