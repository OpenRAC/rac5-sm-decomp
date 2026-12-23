/* RAC5 role
 * Symbol: func_01EC0F40
 * Name: SeekHostFile
 * Kind: descriptive
 * Subsystem: Host / Device operations
 * Confidence: high
 * Behavior: Moves the position of an open host file and returns the new
 *   position. The value -65535 becomes -22; the position is cut to 32 bits.
 * Evidence: hostdrvRegisterDevice stores this address in the seek slot of
 *   the host driver. The body calls sceLseek64. That -65535 is the error of
 *   the request layer is not shown here.
 * Scope: SCUS_976.15, BOOT 0x01EC0F40, one placement
 */

/* USA boot 0x01EC0F40, 56 bytes. */
extern long sceLseek64(int fd, long offset, int whence);

long func_01EC0F40(int fd, long offset, int whence)
{
    int position;

    position = sceLseek64(fd, offset, whence);
    if (position == (int)0xFFFF0001)
        return -0x16;
    return position;
}
