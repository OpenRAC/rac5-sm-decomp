/* RAC5 role
 * Symbol: func_01EA73E8
 * Name: ResumeReadCallback
 * Kind: descriptive
 * Subsystem: Bink / File reader
 * Confidence: high
 * Behavior: Resumes the background read callback of a movie file reader
 *   after a suspension.
 * Evidence: Same slot group as func_01EA7398 in the reader record that
 *   BinkOpen fills. RADCB_resume_callback takes the handler number D_01EFAF84
 *   and the callback record of the reader.
 * Scope: SCUS_976.15, BOOT 0x01EA73E8, one placement
 */

/* USA boot 0x01EA73E8, 40 bytes. */
struct BinkIO {
    unsigned char fields00[0x104];
    unsigned char callback[0x40];
};

extern int D_01EFAF84;
extern void RADCB_resume_callback(int handler, void *callback);

void func_01EA73E8(struct BinkIO *io)
{
    RADCB_resume_callback(D_01EFAF84, io->callback);
}
