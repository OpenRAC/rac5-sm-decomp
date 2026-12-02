/* USA boot 01E94970.
 * Isolated pinned -O2 -G0 SN link reproduces all 248 body bytes. This
 * candidate still requires complete boot integration and review.
 */
extern unsigned int gCommBusy;
extern int gAwaitingInts;
extern int gPrefs_Silent;
extern int gSyncBuffer[];
extern int D_01EF6AF4;
extern unsigned char snd_rpc_record[];
extern const char D_01F20270[];

extern int sceSifCheckStatRpc(int *record);
extern void InvalidDCache(void *start, void *end);
extern void FlushCache(int operation);
extern int printf(const char *format, ...);

int snd_GotReturns(void)
{
    const volatile unsigned int *buffer; /* completion markers written by the IOP */
    unsigned int start;
    unsigned int bytes;

    if (gCommBusy == 0)
        return D_01EF6AF4;
    if (sceSifCheckStatRpc((int *)snd_rpc_record))
        return 0;

    start = gCommBusy;
    bytes = (unsigned int)gAwaitingInts * 4;
    InvalidDCache((void *)start, (void *)(bytes + start + 8));
    buffer = (const volatile unsigned int *)gCommBusy;
    if (buffer[0] == 0xFFFFFFFFu && buffer[gAwaitingInts + 1] == 0xFFFFFFFFu) {
        FlushCache(0);
        if (gCommBusy == (unsigned int)gSyncBuffer)
            D_01EF6AF4 = 2;
        else
            D_01EF6AF4 = 1;
        gCommBusy = 0;
        return D_01EF6AF4;
    }
    if (gPrefs_Silent == 0)
        printf(D_01F20270);
    return 0;
}
