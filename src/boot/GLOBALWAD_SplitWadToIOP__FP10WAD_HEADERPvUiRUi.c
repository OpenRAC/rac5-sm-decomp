/*
 * USA boot SCUS_976.15, 0x01E90400..0x01E90568.
 * Reconstructed from retail. Allocates a copy of the loaded WAD header and
 * its chained file headers. Updates the twelve type-list heads and the
 * 1,024 signature buckets through GLOBALWAD_CopyAndFix.
 * The pointer-returning declaration preserves the observed out-of-line
 * memcpy call without changing that function's ABI.
 * The pinned boot GNU route (-O2 -G0) reproduces all 360 bytes at the
 * retail address and the object of the retained witness.
 */
typedef struct WAD_FILE_HEADER {
    unsigned char unknown00[0x70];
    struct WAD_FILE_HEADER *link70;
    unsigned char unknown74[0x4C];
} WAD_FILE_HEADER;

typedef struct WAD_HEADER {
    unsigned int unknown00;
    WAD_FILE_HEADER *entries[12];
    unsigned char unknown34[0x8C];
    WAD_FILE_HEADER *assets[0x400];
} WAD_HEADER;

extern char D_01F1FE80[];
extern void *MEM_memalign__FUiUi12MEMAssetTypePcUi(unsigned int alignment, unsigned int size,
                                                   int type, char *name, unsigned int line);
extern void *copy_wad_header(void *dest, const void *src, unsigned int n) __asm__("memcpy");
extern WAD_FILE_HEADER *GLOBALWAD_CopyAndFix__FP15WAD_FILE_HEADERRP15WAD_FILE_HEADERPvUiRUi(
    WAD_FILE_HEADER *source, WAD_FILE_HEADER **cursor, void *base, unsigned int parameter,
    unsigned int *offset);

WAD_HEADER *GLOBALWAD_SplitWadToIOP__FP10WAD_HEADERPvUiRUi(
    WAD_HEADER *wad, void *buffer, unsigned int size, unsigned int *used) {
    WAD_FILE_HEADER **entries = wad->entries;
    WAD_HEADER *copy;
    WAD_FILE_HEADER *cursor;
    WAD_FILE_HEADER *node;
    WAD_FILE_HEADER **src;
    WAD_FILE_HEADER **dst;
    WAD_FILE_HEADER **assets;
    unsigned int total;
    unsigned int i;
    unsigned int j;
    unsigned int k;

    total = 0x10C0;
    for (i = 0; i < 12; i++) {
        node = wad->entries[i];
        if (node) {
            do {
                node = node->link70;
                total += 0xC0;
            } while (node);
        }
    }
    copy = (WAD_HEADER *)MEM_memalign__FUiUi12MEMAssetTypePcUi(0x10, total, 0x10, D_01F1FE80, 0x1A4);
    copy_wad_header(copy, wad, 0x10C0);
    assets = copy->assets;
    cursor = (WAD_FILE_HEADER *)((unsigned char *)copy + 0x10C0);
    *used = 0;
    src = entries;
    dst = copy->entries;
    for (j = 0; j < 12; j++) {
        if (*src)
            *dst = GLOBALWAD_CopyAndFix__FP15WAD_FILE_HEADERRP15WAD_FILE_HEADERPvUiRUi(
                *src, &cursor, buffer, size, used);
        dst++;
        src++;
    }
    for (k = 0; k < 0x400; k++) {
        if (*assets)
            *assets = GLOBALWAD_CopyAndFix__FP15WAD_FILE_HEADERRP15WAD_FILE_HEADERPvUiRUi(
                *assets, &cursor, buffer, size, used);
        assets++;
    }
    return copy;
}
