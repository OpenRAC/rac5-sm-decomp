/* RAC5 role
 * Symbol: func_01ED8BA0
 * Name: CopyWordsForTable
 * Kind: descriptive
 * Subsystem: Kernel library / Startup
 * Confidence: high
 * Behavior: Copies whole words from one address to another and returns 0.
 * Evidence: The body at 0x01ED8C30 installs this body as system call 0x5A,
 *   so that it runs in kernel mode, and uses its address to find the system
 *   call table.
 * Scope: SCUS_976.15, BOOT 0x01ED8BA0, one placement
 */

/* USA boot 0x01ED8BA0, 56 bytes. Copies whole words. Runs as a system call. */
int func_01ED8BA0(unsigned int *destination, const unsigned int *source, unsigned int size)
{
    unsigned int i;

    size /= 4;
    for (i = 0; i < size; i++)
        *destination++ = *source++;
    return 0;
}
