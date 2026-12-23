/* RAC5 role
 * Symbol: func_01ED9120
 * Name: CopyWordsForAlarm
 * Kind: descriptive
 * Subsystem: Kernel library / Startup
 * Confidence: high
 * Behavior: Copies whole words from one address to another and returns 0.
 * Evidence: InitAlarm installs this body as system call 0x5A from the table
 *   at 0x01EFFF50 and copies its own code to 0x80076000 with it.
 * Scope: SCUS_976.15, BOOT 0x01ED9120, one placement
 */

/* USA boot 0x01ED9120, 56 bytes. Copies whole words. Runs as a system call. */
int func_01ED9120(unsigned int *destination, const unsigned int *source, unsigned int size)
{
    unsigned int i;

    size /= 4;
    for (i = 0; i < size; i++)
        *destination++ = *source++;
    return 0;
}
