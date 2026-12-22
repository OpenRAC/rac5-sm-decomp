/* RAC5 role
 * Symbol: sceSifExitCmd
 * Name: sceSifExitCmd
 * Kind: recovered
 * Subsystem: SIF / Commands
 * Confidence: high
 * Behavior: Shuts the command layer down: disables DMA channel 5, removes its
 *   handler and clears the initialized flag.
 * Evidence: The boot symbol table names this address. dma_handler_slot holds the
 *   handler id. sceSifExitRpc calls this body and uses no result.
 * Scope: SCUS_976.15, BOOT 0x01ED38C0, one placement
 */

/* USA boot 0x01ED38C0, 52 bytes. */
extern int DisableDmac(int channel);
extern int RemoveDmacHandler(int channel, int handler);
extern int dma_handler_slot;
extern int sif_dma_busy;

void sceSifExitCmd(void) {
    DisableDmac(5);
    RemoveDmacHandler(5, dma_handler_slot);
    sif_dma_busy = 0;
}
