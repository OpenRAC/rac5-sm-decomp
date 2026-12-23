/* RAC5 role
 * Symbol: WAD_DecompCallback__FPUc
 * Name: WAD_DecompCallback
 * Kind: recovered
 * Subsystem: Files / WAD loading
 * Confidence: high
 * Behavior: Refill function of the WAD unpacker: waits for the read that is
 *   under way, sends the number of open bytes as progress and starts the read
 *   of the next 512 KB into the other half of the buffer. Returns the address
 *   of the next piece, or null after an error.
 * Evidence: The boot symbol table names this address. func_01E8CC10 passes
 *   this address to TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc. D_01EF5CE4 is
 *   the open file and D_01EF5CE8 the number of packed bytes that are not
 *   requested yet; both are set by func_01E8CC10.
 * Scope: SCUS_976.15, BOOT 0x01E8CB30, one placement
 */

/* USA boot 0x01E8CB30, 224 bytes. */
enum {
    WAD_READ_CHUNK_BYTES = 0x80000,
    WAD_SECTOR_BYTES = 0x800
};

extern int D_01EF5CE4;               /* Open stream handle. */
extern unsigned int D_01EF5CE8;      /* Compressed bytes still to queue. */

extern int higIoWaitAsync__FiPUi(int handle, unsigned int *result);
extern int MCPI_GetTheirMsgBoxId__Fv(void);
extern int MCPI_SendProgress__Fii(int box, int progress);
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
