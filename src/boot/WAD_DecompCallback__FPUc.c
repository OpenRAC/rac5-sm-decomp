/*
 * USA boot 0x01E8CB30, 224 bytes. An isolated SN link reproduces the complete
 * body with the pinned GNU EE profile (-O2 -G0).
 * WAD_LoadInternal passes this refill callback to TJZIP_Decompress.
 * Before integration, reconcile the wait wrapper's signed return and the
 * parser's callback declaration with their retail callers.
 */

enum {
    WAD_READ_CHUNK_BYTES = 0x80000,
    WAD_SECTOR_BYTES = 0x800
};

extern int D_01EF5CE4;               /* Open stream handle. */
extern unsigned int D_01EF5CE8;      /* Compressed bytes still to queue. */

extern int higIoWaitAsync__FiPUi(int handle, unsigned int *result);
extern int MCPI_GetTheirMsgBoxId__Fv(void);
extern void MCPI_SendProgress__Fii(int box, int progress);
extern int HIT_freadAsync__FPvUiUiPi(void *buffer, unsigned int size,
                                   unsigned int count, int handle);

unsigned char *WAD_DecompCallback__FPUc(unsigned char *limit)
{
    unsigned int completed;
    unsigned int remaining;
    unsigned int bytes;
    unsigned char *next;
    int box;

    if (higIoWaitAsync__FiPUi(D_01EF5CE4, &completed) < 0)
        return 0;

    remaining = D_01EF5CE8;
    if (remaining == 0)
        return limit + WAD_READ_CHUNK_BYTES;

    if (remaining >= WAD_READ_CHUNK_BYTES) {
        bytes = WAD_READ_CHUNK_BYTES;
        D_01EF5CE8 = remaining - bytes;
    } else {
        D_01EF5CE8 = 0;
        bytes = remaining;
    }

    box = MCPI_GetTheirMsgBoxId__Fv();
    MCPI_SendProgress__Fii(box, D_01EF5CE8);
    next = limit + WAD_READ_CHUNK_BYTES;
    if (HIT_freadAsync__FPvUiUiPi(next,
            (bytes + WAD_SECTOR_BYTES - 1) & ~(WAD_SECTOR_BYTES - 1U),
            1, D_01EF5CE4) != 0)
        next = 0;
    return next;
}
