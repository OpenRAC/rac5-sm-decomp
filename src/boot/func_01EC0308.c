/* RAC5 role
 * Symbol: func_01EC0308
 * Name: WriteCardFile
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Writes to an open memory card file, waits for the end of the
 *   command and returns the byte count or a negative error.
 * Evidence: mcdrvRegisterDevices stores this address in the write slot of
 *   the memory card driver. The body calls sceMcWrite and sceMcSync.
 *   func_01EBFB60 turns the library result into an error of the file layer.
 * Scope: SCUS_976.15, BOOT 0x01EC0308, one placement
 */

/* USA boot 0x01EC0308, 52 bytes. */
extern int sceMcWrite(int fd, unsigned char *buf, int size);
extern int sceMcSync(int mode, int *command, int *result);
extern int func_01EBFB60(int result);

int func_01EC0308(int fd, const void *src, int size)
{
    int command;
    int result;

    sceMcWrite(fd, (unsigned char *)src, size);
    sceMcSync(0, &command, &result);
    return func_01EBFB60(result);
}
