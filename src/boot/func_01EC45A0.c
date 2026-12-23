/* RAC5 role
 * Symbol: func_01EC45A0
 * Name: FinishCardInfoCommand
 * Kind: descriptive
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Ends a memory card information command. Copies the card type,
 *   the free clusters and the format state from the reply, read through the
 *   uncached address, to the places the caller of the command asked for and
 *   signals the semaphore that sceMcSync waits for.
 * Evidence: The body reads the targets G_INFO2C, G_INFO30 and G_INFO34,
 *   which sceMcGetInfo fills, and calls iSignalSema with MC_SYNC_SEMA.
 *   sceMcGetInfo passes this address as its completion callback.
 * Scope: SCUS_976.15, BOOT 0x01EC45A0, one placement
 */

/* USA boot 0x01EC45A0, 88 bytes. */
struct CardInfoReply {
    int type;
    int free_clusters;
    unsigned char reserved_08[0x88];
    int formatted;
};

extern int *G_INFO2C;
extern int *G_INFO30;
extern int *G_INFO34;
extern int MC_SYNC_SEMA;
extern int iSignalSema(int);

void func_01EC45A0(void *reply)
{
    struct CardInfoReply *info = (struct CardInfoReply *)((unsigned int)reply | 0x20000000);

    if (G_INFO2C != 0)
        *G_INFO2C = info->type;
    if (G_INFO30 != 0)
        *G_INFO30 = info->free_clusters;
    if (G_INFO34 != 0)
        *G_INFO34 = info->formatted;
    iSignalSema(MC_SYNC_SEMA);
}
