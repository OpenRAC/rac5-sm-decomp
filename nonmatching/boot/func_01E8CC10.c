/* USA boot at 0x01E8CC10. Isolated gnu-ee-trial-divpad-blockmove/pinned link emitted 992
 * bytes for a 1056-byte retail body. 251 word positions differ, starting at +0x4.
 * Reopen with the measured 32-byte header copy schedules and a reconciled wait-helper
 * return contract. Resolve ownership of the same source form across the boot and SNR2
 * placements.
 */

/* Read, decompress and relocate a USA boot WAD. */

typedef unsigned char Byte;

typedef struct {
    Byte reserved_00[0x34];
    unsigned int checksum;
    unsigned int version;
    unsigned int unpacked_bytes;
    unsigned int packed_bytes;
    Byte reserved_44[0x7c];
} WadHeader;

typedef union {
    WadHeader header;
    unsigned long long words[256];
    Byte bytes[2048];
} HeaderSector;

typedef struct __attribute__((packed)) {
    unsigned long long words[4];
} PackedHeaderBlock;

extern int D_01EF5CE4;
extern unsigned int D_01EF5CE8;
extern const char D_01F1F628[];
extern const char D_01F1F630[];
extern const char D_01F1F638[];

extern int HIT_fopen_internal__FPCcT0(const char *, const char *);
extern int HIT_fread__FPvUiUiPi(void *, unsigned int, unsigned int, int);
extern int HIT_freadAsync__FPvUiUiPi(void *, unsigned int, unsigned int, int);
extern void HIT_fseek__FPii9SEEKPARAM(int, int, int);
extern void HIT_fclose__FPi(int);
extern void *memset(void *, int, unsigned int);
extern int memcmp(const void *, const void *, unsigned int);
extern void *PS2HEAP_Malloc__FUi(unsigned int);
extern void PS2HEAP_Free__FPv(void *);
extern void *MEM_memalign__FUiUi12MEMAssetTypePcUi(unsigned int, unsigned int, int,
                                                   const char *, unsigned int);
extern void *MEM_malloc__FUi12MEMAssetTypePcUi(unsigned int, int, const char *, unsigned int);
extern void MEM_free__FPvPcUi(void *, const char *, unsigned int);
extern unsigned int TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc(
    Byte *, Byte *, unsigned int, unsigned int *, Byte *, Byte *(*)(Byte *));
extern Byte *WAD_DecompCallback__FPUc(Byte *);
extern int higIoWaitAsync__FiPUi(int, unsigned int *);
extern int MCPI_GetTheirMsgBoxId__Fv(void);
extern void MCPI_SendProgress__Fii(int, int);
extern void WAD_OffsetsToPointers__FP10WAD_HEADER(WadHeader *);

int func_01E8CC10(const char *name, WadHeader **header, Byte **workspace, int in_place)
{
    HeaderSector source;
    WadHeader *wad;
    Byte *work = 0;
    Byte *compressed;
    unsigned int checksum;
    unsigned int wait_status;
    unsigned int bytes;
    unsigned int i;

    D_01EF5CE4 = HIT_fopen_internal__FPCcT0(name, D_01F1F628);
    if (D_01EF5CE4 == 0)
        return 0;
    memset(&source.header, 0, sizeof(source.header));
    if (HIT_fread__FPvUiUiPi(&source, sizeof(source), 1, D_01EF5CE4) != 1 ||
        memcmp(&source, D_01F1F630, 4) != 0 || source.header.version != 6)
        goto close_error;

    if (in_place == 1) {
        wad = *header;
        compressed = PS2HEAP_Malloc__FUi((source.header.packed_bytes + 0x8bfU) & ~2047U);
        if (compressed == 0)
            return 0;
    } else {
        if (workspace == 0) {
            wad = MEM_memalign__FUiUi12MEMAssetTypePcUi(
                64, source.header.unpacked_bytes + sizeof(WadHeader), 16, D_01F1F638, 0x134);
            work = MEM_malloc__FUi12MEMAssetTypePcUi(0x20800, 0, D_01F1F638, 0x13a);
        } else {
            wad = (WadHeader *)*workspace;
            work = (Byte *)wad + source.header.unpacked_bytes + sizeof(WadHeader);
            *workspace = (Byte *)(((unsigned int)work + 0x20013U) & ~15U);
        }

        if (wad == 0)
            goto read_error;
        if (work == 0)
            goto free_wad;
        compressed = (Byte *)(((unsigned int)wad + source.header.unpacked_bytes -
                               source.header.packed_bytes + 0x200c0U) & ~15U);
    }

    HIT_fseek__FPii9SEEKPARAM(D_01EF5CE4, 0, 2);
    if ((unsigned int)wad & 7) {
        PackedHeaderBlock *dest = (PackedHeaderBlock *)wad;
        for (i = 0; i < sizeof(WadHeader) / sizeof(*dest); i++)
            dest[i] = ((PackedHeaderBlock *)source.words)[i];
    } else {
        unsigned long long *dest = (unsigned long long *)wad;
        for (i = 0; i < sizeof(WadHeader) / sizeof(*dest); i++)
            dest[i] = source.words[i];
    }

    if (HIT_fread__FPvUiUiPi(compressed, 1, 0x80000, D_01EF5CE4) == 0 ||
        HIT_freadAsync__FPvUiUiPi(compressed + 0x80000, 1, 0x80000, D_01EF5CE4) != 0)
        goto read_error;

    D_01EF5CE8 = source.header.packed_bytes - 0x7ff40U;
    bytes = TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc(
        compressed + sizeof(WadHeader), (Byte *)wad + sizeof(WadHeader),
        source.header.packed_bytes, &checksum, compressed + 0x80000, WAD_DecompCallback__FPUc);
    if (higIoWaitAsync__FiPUi(D_01EF5CE4, &wait_status) < 0)
        goto read_error;

    MCPI_SendProgress__Fii(MCPI_GetTheirMsgBoxId__Fv(), 0);
    if (in_place == 1) {
        PS2HEAP_Free__FPv(compressed);
    } else {
        if (workspace == 0) {
            MEM_free__FPvPcUi(work, 0, 0);
            work = 0;
        }
        *header = wad;
    }

    HIT_fclose__FPi(D_01EF5CE4);
    if (bytes != (*header)->unpacked_bytes || checksum != (*header)->checksum) {
        if (work != 0)
            MEM_free__FPvPcUi(work, 0, 0);
        if (wad != 0)
            MEM_free__FPvPcUi(wad, 0, 0);
        return 0;
    }

    WAD_OffsetsToPointers__FP10WAD_HEADER(*header);
    if (work != 0)
        MEM_free__FPvPcUi(work, 0, 0);
    return 1;

read_error:
    if (work != 0)
        MEM_free__FPvPcUi(work, 0, 0);
free_wad:
    if (wad != 0)
        MEM_free__FPvPcUi(wad, 0, 0);
close_error:
    HIT_fclose__FPi(D_01EF5CE4);
    return 0;
}
