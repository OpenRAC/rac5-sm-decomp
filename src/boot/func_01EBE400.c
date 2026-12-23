/* RAC5 role
 * Symbol: func_01EBE400
 * Name: SeekHardDiskPartition
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Moves the position of an open partition with a 32-bit offset and
 *   returns the new position or a negative error.
 * Evidence: hdddrvRegisterDevice stores this address in the partition seek
 *   slot of the hard disk driver. The body only calls sceLseek.
 * Scope: SCUS_976.15, BOOT 0x01EBE400, one placement
 */

/* USA boot 0x01EBE400, 28 bytes. */
extern int sceLseek(int fd, int offset, int whence);

int func_01EBE400(int fd, int offset, int origin)
{
    return sceLseek(fd, offset, origin);
}
