/* USA LEVEL_20.REL copy of the accepted boot source src/boot/MEM_memalign__FUiUi12MEMAssetTypePcUi.c (boot 0x01E8C588),
   placed at 0x0CA4E8..+140. Calls and data use this module's local addresses;
   the comments below describe the boot original. */
/* MEM_memalign__FUiUi12MEMAssetTypePcUi -- carves an aligned block from the main heap and records the usage by asset type. */
typedef struct {
    void *base;
    unsigned int size;
    unsigned char *cursor;
    void *last;
    unsigned int remaining;
    unsigned char pad[4];
    int count;
} tMemContext;

extern tMemContext D_001A2E28;
extern void func_0CA468(int type, unsigned int size);

void *MEM_memalign__FUiUi12MEMAssetTypePcUi(unsigned int align, unsigned int size, int type, char *name, unsigned int extra) {
    unsigned int remaining = D_001A2E28.remaining;
    unsigned char *block;
    unsigned int used;

    if (size + align < remaining) {
        block = (unsigned char *)(((unsigned int)D_001A2E28.cursor + (align - 1)) & (0 - align));
        D_001A2E28.count = D_001A2E28.count + 1;
        used = block - D_001A2E28.cursor + size;
        D_001A2E28.cursor = block + size;
        D_001A2E28.last = block;
        D_001A2E28.remaining = remaining - used;
        func_0CA468(type, used);
        return block;
    }
    return 0;
}
