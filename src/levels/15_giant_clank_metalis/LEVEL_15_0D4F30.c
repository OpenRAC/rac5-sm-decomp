/* USA LEVEL_15/LEVEL_21:0x0D4F30 (140 bytes), MEM_memalign__FUiUi12MEMAssetTypePcUi.
 * Placement adaptation of the accepted frontend MEM_memalign__FUiUi12MEMAssetTypePcUi.c.
 */
typedef struct {
    void *base;
    unsigned int size;
    unsigned char *cursor;
    void *last;
    unsigned int remaining;
    unsigned char pad[4];
    int count;
} tMemContext;

extern tMemContext D_00248DA8;
extern void func_0D4EB0(int index, int value);

void *func_0D4F30(unsigned int align, unsigned int size, int type, char *name, unsigned int extra) {
    unsigned int remaining = D_00248DA8.remaining;
    unsigned char *block;
    unsigned int used;

    if (size + align < remaining) {
        block = (unsigned char *)(((unsigned int)D_00248DA8.cursor + (align - 1)) & (0 - align));
        D_00248DA8.count = D_00248DA8.count + 1;
        used = block - D_00248DA8.cursor + size;
        D_00248DA8.cursor = block + size;
        D_00248DA8.last = block;
        D_00248DA8.remaining = remaining - used;
        func_0D4EB0(type, used);
        return block;
    }
    return 0;
}
