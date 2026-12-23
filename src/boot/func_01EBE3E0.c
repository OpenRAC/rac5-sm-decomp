/* RAC5 role
 * Symbol: func_01EBE3E0
 * Name: SeekHardDiskFile
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Moves the position of an open file on the hard disk device with
 *   a 64-bit offset and returns the new position or a negative error.
 * Evidence: hdddrvRegisterDevice stores this address in the file seek slot
 *   of the hard disk driver. The body only calls sceLseek64.
 * Scope: SCUS_976.15, BOOT 0x01EBE3E0, one placement
 */

/* USA boot 0x01EBE3E0, 28 bytes. */
extern long sceLseek64(int fd, long offset, int whence);

long func_01EBE3E0(int fd, long offset, int origin)
{
    return sceLseek64(fd, offset, origin);
}
