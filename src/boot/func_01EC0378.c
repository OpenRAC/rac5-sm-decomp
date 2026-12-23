/* RAC5 role
 * Symbol: func_01EC0378
 * Name: SeekCardFile
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Moves the position of an open memory card file, waits for the
 *   end of the command and returns the new position or the error of the card
 *   library. Only the low 32 bits of the offset count.
 * Evidence: mcdrvRegisterDevices stores this address in the seek slot of the
 *   memory card driver. The body calls sceMcSeek and sceMcSync. Unlike its
 *   neighbors it returns the library result without conversion.
 * Scope: SCUS_976.15, BOOT 0x01EC0378, one placement
 */

/* USA boot 0x01EC0378, 56 bytes. Seek operation of the memory card device.
 * The result of the library is returned without conversion.
 */
extern int sceMcSeek(int file_descriptor, int offset, int origin);
extern int sceMcSync(int mode, int *command, int *result);

int func_01EC0378(int fd, long offset, int whence)
{
    int command;
    int result;

    sceMcSeek(fd, offset, whence);
    sceMcSync(0, &command, &result);
    return result;
}
