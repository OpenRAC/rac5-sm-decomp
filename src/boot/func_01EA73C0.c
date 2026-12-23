/* RAC5 role
 * Symbol: func_01EA73C0
 * Name: TryToSuspendReadCallback
 * Kind: descriptive
 * Subsystem: Bink / File reader
 * Confidence: high
 * Behavior: Tries to suspend the background read callback of a movie file
 *   reader and returns the result of the attempt.
 * Evidence: Same slot group as func_01EA7398 in the reader record that
 *   BinkOpen fills. RADCB_try_to_suspend_callback takes the handler number
 *   D_01EFAF84 and the callback record of the reader.
 * Scope: SCUS_976.15, BOOT 0x01EA73C0, one placement
 */

/* USA boot 0x01EA73C0, 40 bytes. */
struct BinkIO {
    unsigned char fields00[0x104];
    unsigned char callback[0x40];
};

extern int D_01EFAF84;
extern int RADCB_try_to_suspend_callback(int handler, void *callback);

int func_01EA73C0(struct BinkIO *io)
{
    return RADCB_try_to_suspend_callback(D_01EFAF84, io->callback);
}
