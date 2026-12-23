/* RAC5 role
 * Symbol: _hdddrvPowerOffThread
 * Name: _hdddrvPowerOffThread
 * Kind: recovered
 * Subsystem: Storage / Power off
 * Confidence: high
 * Behavior: Thread body that waits on the semaphore given as its argument,
 *   sends one device command to the pfs device and repeats another to dev9x
 *   until it succeeds, then asks the disc system to switch the console off
 *   until the request is accepted. It then waits again and never returns.
 * Evidence: The boot symbol table names it as the power-off thread and it
 *   calls WaitSema, sceDevctl and sceCdPowerOff with the literal device names.
 *   The meaning of the two command numbers is not established by this code.
 * Scope: SCUS_976.15, BOOT 0x01EBDBF8, one placement
 */

/* USA boot 0x01EBDBF8, 152 bytes. */
extern int WaitSema(int sema);
extern int sceDevctl(const char *device, int command, const void *argument,
                     unsigned argument_size, void *output, unsigned output_size);
extern int sceCdPowerOff(int *status);

void _hdddrvPowerOffThread(int sema)
{
    int status = 0;

    for (;;) {
        WaitSema(sema);
        sceDevctl("pfs:", 0x5003, 0, 0, 0, 0);
        while (sceDevctl("dev9x:", 0x4402, 0, 0, 0, 0) < 0)
            ;
        while (sceCdPowerOff(&status) == 0 || status != 0)
            ;
    }
}
