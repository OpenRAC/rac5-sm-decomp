/* RAC5 role
 * Symbol: func_01EBED98
 * Name: ReadDiscSectorsBlocking
 * Kind: descriptive
 * Subsystem: Hard disk / Disc access
 * Confidence: high
 * Behavior: Reads disc sectors into a buffer and waits for them. Repeats the
 *   request until it is accepted and the whole read until the drive reports no
 *   error. Always returns 0.
 * Evidence: The body calls sceCdSync, sceCdRead and sceCdGetError. The mode
 *   bytes are 0, 1 and 0.
 * Scope: SCUS_976.15, BOOT 0x01EBED98, one placement
 */

/* USA boot 0x01EBED98, 148 bytes. Called from the disk driver code that
 * follows hdddrvRegisterDevice.
 */
extern int sceCdSync(int mode);
extern int sceCdRead(int lba, int sectors, void *buffer, unsigned char *mode);
extern int sceCdGetError(void);

int func_01EBED98(int lba, int sectors, void *buffer)
{
    unsigned char mode[4];

    mode[0] = 0;
    mode[1] = 1;
    mode[2] = 0;
    do {
        sceCdSync(0);
        while (sceCdRead(lba, sectors, buffer, mode) != 1)
            ;
        sceCdSync(0);
    } while (sceCdGetError());
    return 0;
}
