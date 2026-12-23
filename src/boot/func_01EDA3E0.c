/* RAC5 role
 * Symbol: func_01EDA3E0
 * Name: CopyWordsForExtension
 * Kind: descriptive
 * Subsystem: Kernel library / Startup
 * Confidence: high
 * Behavior: Copies whole words from one address to another and returns 0.
 * Evidence: InitTLBFunctions installs this body as system call 0x5A from the
 *   table at 0x01F00340 and copies the kernel extension to 0x80075000 with it.
 * Scope: SCUS_976.15, BOOT 0x01EDA3E0, one placement
 */

/* USA boot 0x01EDA3E0, 56 bytes. Copies whole words. Runs as a system call. */
int func_01EDA3E0(unsigned int *destination, const unsigned int *source, unsigned int size)
{
    unsigned int i;

    size /= 4;
    for (i = 0; i < size; i++)
        *destination++ = *source++;
    return 0;
}
