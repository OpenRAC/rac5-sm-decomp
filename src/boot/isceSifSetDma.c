/* RAC5 role
 * Symbol: isceSifSetDma
 * Name: isceSifSetDma
 * Kind: recovered
 * Subsystem: SIF / Transfers
 * Confidence: high
 * Behavior: Starts a list of transfers to the I/O processor from an
 *   interrupt handler. While transfers are announced by a packet it adds that
 *   packet, otherwise it calls the system directly. Returns the transfer
 *   number or 0.
 * Evidence: The boot symbol table names this address. sif_dma_busy is the
 *   word that sceSifSetDma reads under the name sceSifDmaSuspendFlag.
 *   func_01ED34B8 adds the packet, _isceSifSetDma is the system call.
 * Scope: SCUS_976.15, BOOT 0x01ED3608, one placement
 */

/* USA boot 0x01ED3608, 56 bytes. */
extern int sif_dma_busy;
extern int func_01ED34B8(void *transfers, int count, int in_interrupt);
extern int _isceSifSetDma(void *transfers, int count);

int isceSifSetDma(void *transfers, int count) {
    int r;

    if (sif_dma_busy) r = func_01ED34B8(transfers, count, 1);
    else r = _isceSifSetDma(transfers, count);
    return r;
}
