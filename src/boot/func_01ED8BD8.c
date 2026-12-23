/* RAC5 role
 * Symbol: func_01ED8BD8
 * Name: FindWord
 * Kind: descriptive
 * Subsystem: Kernel library / Startup
 * Confidence: high
 * Behavior: Searches memory from a start to an end address for a word and
 *   returns its address, or 0 when it is not there.
 * Evidence: The body at 0x01ED8C30 installs this body as system call 0x83
 *   and calls it through the body at 0x01ED8C18 to search the kernel memory
 *   for handler addresses.
 * Scope: SCUS_976.15, BOOT 0x01ED8BD8, one placement
 */

/* USA boot 0x01ED8BD8, 64 bytes. Runs as a system call. */
unsigned int *func_01ED8BD8(unsigned int *position, unsigned int *end, unsigned int value)
{
    while (*position != value && position < end)
        position++;
    if (!(position < end))
        position = 0;
    return position;
}
