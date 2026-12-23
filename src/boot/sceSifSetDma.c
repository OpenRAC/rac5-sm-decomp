/* RAC5 role
 * Symbol: sceSifSetDma
 * Name: sceSifSetDma
 * Kind: recovered
 * Subsystem: SIF / Transfers
 * Confidence: high
 * Behavior: Starts a list of transfers to the I/O processor. While transfers
 *   are announced by a packet it adds that packet, otherwise it calls the
 *   system directly. Returns the transfer number or 0.
 * Evidence: The boot symbol table names this address. sceSifDmaSuspendFlag
 *   is read with interrupts disabled. func_01ED34B8 adds the packet,
 *   _sceSifSetDma is the system call.
 * Scope: SCUS_976.15, BOOT 0x01ED3580, one placement
 */

/* USA boot 0x01ED3580, 136 bytes. */
extern int sceSifDmaSuspendFlag;
extern int DIntr(void);
extern int EIntr(void);
extern int func_01ED34B8(void *transfers, int count, int in_interrupt);
extern int _sceSifSetDma(void *sdd, int len);

int sceSifSetDma(void *sdd, int len) {
    int intr;
    intr = DIntr();
    if (sceSifDmaSuspendFlag) {
        if (intr)
            EIntr();
        return func_01ED34B8(sdd, len, 0);
    }
    if (intr)
        EIntr();
    return _sceSifSetDma(sdd, len);
}
