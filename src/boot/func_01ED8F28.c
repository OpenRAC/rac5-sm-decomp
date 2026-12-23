/* RAC5 role
 * Symbol: func_01ED8F28
 * Name: CopyBytesToKernel
 * Kind: descriptive
 * Subsystem: Kernel library / Startup
 * Confidence: high
 * Behavior: Copies bytes from one address to another and returns 0.
 * Evidence: The body at 0x01ED8F68 installs this body as system call 0x5A
 *   from the table at 0x01EFF7E0 and uses it to write into kernel memory.
 * Scope: SCUS_976.15, BOOT 0x01ED8F28, one placement
 */

/* USA boot 0x01ED8F28, 48 bytes. Copies bytes. Runs as a system call. */
int func_01ED8F28(unsigned char *destination, const unsigned char *source, unsigned int size)
{
    unsigned int i;

    for (i = 0; i < size; i++)
        *destination++ = *source++;
    return 0;
}
