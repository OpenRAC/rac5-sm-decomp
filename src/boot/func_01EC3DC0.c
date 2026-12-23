/* RAC5 role
 * Symbol: func_01EC3DC0
 * Name: FinishCardCommand
 * Kind: descriptive
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Ends a memory card command that returns no data: signals the
 *   semaphore that sceMcSync waits for. Runs as a completion callback in
 *   interrupt context.
 * Evidence: The body calls iSignalSema with MC_SYNC_SEMA. The card functions
 *   pass this address as the completion callback of their request.
 * Scope: SCUS_976.15, BOOT 0x01EC3DC0, one placement
 */

/* USA boot 0x01EC3DC0, 12 bytes. */
extern int MC_SYNC_SEMA;
extern int iSignalSema(int);

void func_01EC3DC0(void)
{
    iSignalSema(MC_SYNC_SEMA);
}
