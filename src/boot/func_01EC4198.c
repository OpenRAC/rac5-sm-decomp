/* RAC5 role
 * Symbol: func_01EC4198
 * Name: FinishCardReadCommand
 * Kind: descriptive
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Ends a memory card read. Copies the unaligned first and last
 *   bytes from the reply to the read target, through both the cached and the
 *   uncached address, and signals the semaphore that sceMcSync waits for.
 * Evidence: The reply holds two sizes, two targets and two 64-byte areas and
 *   is read through the uncached address. sceMcRead passes this address as its
 *   completion callback and the body ends with iSignalSema on MC_SYNC_SEMA.
 * Scope: SCUS_976.15, BOOT 0x01EC4198, one placement
 */

/* USA boot 0x01EC4198, 176 bytes. */
struct CardReadTail {
    int head_size;
    int tail_size;
    unsigned char *head_target;
    unsigned char *tail_target;
    unsigned char head[64];
    unsigned char tail[64];
};

extern int MC_SYNC_SEMA;
extern int iSignalSema(int);

void func_01EC4198(void *argument)
{
    struct CardReadTail *done = (struct CardReadTail *)((unsigned int)argument | 0x20000000);
    unsigned char *cached;
    unsigned char *direct;
    int i;

    if (done->head_size != 0) {
        cached = done->head_target;
        direct = (unsigned char *)((unsigned int)cached | 0x20000000);
        for (i = 0; i < done->head_size; i++)
            *direct++ = *cached++ = done->head[i];
    }
    if (done->tail_size != 0) {
        cached = done->tail_target;
        direct = (unsigned char *)((unsigned int)cached | 0x20000000);
        for (i = 0; i < done->tail_size; i++)
            *direct++ = *cached++ = done->tail[i];
    }
    iSignalSema(MC_SYNC_SEMA);
}
