/* RAC5 role
 * Symbol: sceMcSync
 * Name: sceMcSync
 * Kind: recovered
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Reports the state of the running memory card command, waiting for
 *   its end in mode 0. Returns 1 with the command number and result when it is
 *   complete, 0 while it runs and -1 when there is none. A completed command
 *   frees the library for the next one.
 * Evidence: The boot symbol table names this address. MC_SYNC_SEMA signals the
 *   end of a command, MC_STATUS holds its number and MC_OUTBUF its result.
 * Scope: SCUS_976.15, BOOT 0x01EC44D8, one placement
 */

/* USA boot 0x01EC44D8, 196 bytes. The three words follow the names of the
 * accepted sceMc sources.
 */
extern int MC_STATUS;
extern int MC_SEMA;
extern int MC_SYNC_SEMA;
extern int MC_OUTBUF;
extern int PollSema(int);
extern int WaitSema(int);
extern int SignalSema(int);

int sceMcSync(int mode, int *code, int *result) {
    int r;
    unsigned int wait;
    if (MC_STATUS == 0)
        return -1;
    r = PollSema(MC_SYNC_SEMA);
    if (r < 0) wait = 1; else wait = 0;
    if (mode == 0 && wait) {
        WaitSema(MC_SYNC_SEMA);
        wait = 0;
    }
    wait = (wait < 1);
    if (code != 0)
        *code = MC_STATUS;
    if (wait) {
        MC_STATUS = 0;
        if (result != 0)
            *result = MC_OUTBUF;
        SignalSema(MC_SEMA);
    }
    return wait;
}
