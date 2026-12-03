/*
 * USA boot SCUS_976.15 func_01E7B860 at 0x01E7B860.
 * Pinned pinned compiler and GNU assembler. The isolated SN link reproduces
 * all 72 body bytes.
 * The second PAR pool stores the supplied signed count and allocates count
 * times 0x2C bytes, using the original allocation label.
 */

typedef struct {
    unsigned char unknown[0xC];
    void *storage;
    int count;
} Pool;

extern void *MEM_malloc__FUi12MEMAssetTypePcUi(unsigned int size, int type,
                                               char *name, unsigned int line);
extern char D_01F1E948[];

void func_01E7B860(void *pool, int count)
{
    Pool *state = pool;

    state->count = count;
    state->storage = MEM_malloc__FUi12MEMAssetTypePcUi(
        (unsigned int)count * 0x2cu, 0, D_01F1E948, 242);
}
