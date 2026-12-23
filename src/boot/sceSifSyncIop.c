/* RAC5 role
 * Symbol: sceSifSyncIop
 * Name: sceSifSyncIop
 * Kind: recovered
 * Subsystem: SIF / Reboot
 * Confidence: high
 * Behavior: Tests whether the I/O processor has finished its reset. If so it
 *   starts the terminal output again, runs the registered functions of both
 *   tables with event 1 and returns 1. Otherwise it returns 0.
 * Evidence: The boot symbol table names this address. sceSifGetReg(4) reads
 *   the state that the other processor reports. sceSifResetIop runs the same
 *   tables with event 0.
 * Scope: SCUS_976.15, BOOT 0x01ED8970, one placement
 */

/* USA boot 0x01ED8970, 80 bytes. */
extern int sceSifGetReg(int no);
extern void sceResetttyinit(void);
extern void sceSifExecNotifyHandler(int system, int event);

int sceSifSyncIop(void) {
    if (sceSifGetReg(4) & 0x40000) {
        sceResetttyinit();
        sceSifExecNotifyHandler(1, 1);
        sceSifExecNotifyHandler(0, 1);
        return 1;
    }
    return 0;
}
