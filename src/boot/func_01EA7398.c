/* RAC5 role
 * Symbol: func_01EA7398
 * Name: SuspendReadCallback
 * Kind: descriptive
 * Subsystem: Bink / File reader
 * Confidence: high
 * Behavior: Suspends the background read callback of a movie file reader.
 * Evidence: BinkOpen stores the four functions from 0x01EA7398 to 0x01EA7410
 *   in its reader record. The callback record lies 0x104 bytes into the reader
 *   and D_01EFAF84 is the handler number that BinkClose unregisters for it.
 * Scope: SCUS_976.15, BOOT 0x01EA7398, one placement
 */

/* USA boot 0x01EA7398, 40 bytes. */
struct BinkIO {
    unsigned char fields00[0x104];
    unsigned char callback[0x40];
};

extern int D_01EFAF84;
extern void RADCB_suspend_callback(int handler, void *callback);

void func_01EA7398(struct BinkIO *io)
{
    RADCB_suspend_callback(D_01EFAF84, io->callback);
}
