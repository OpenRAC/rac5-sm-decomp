/* RAC5 role
 * Symbol: func_01E8CC10
 * Name: LoadWadFile
 * Kind: descriptive
 * Subsystem: Files / WAD loading
 * Confidence: high
 * Behavior: Loads a packed WAD file and unpacks it. The first sector must
 *   start with the text HIG! and hold version 6. In mode 1 the output is the
 *   buffer of the caller and the packed data gets a heap buffer; otherwise the
 *   output comes from the arena of the caller or from a new allocation. The
 *   data is read in pieces while it is unpacked. The unpacked size and the
 *   checksum must agree with the header. On success the tables are relocated
 *   and the result is 1; a failure releases the buffers and gives 0.
 * Evidence: WAD_Load__FPCcP10WAD_HEADER and WAD_Load__FPCcPP10WAD_HEADERPPUc
 *   repeat it until it succeeds. TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc
 *   unpacks with the refill function WAD_DecompCallback__FPUc, and the
 *   allocation text names SHARED/WAD/wadLoad.cpp.
 * Scope: SCUS_976.15, BOOT 0x01E8CC10, one placement
 */

/* USA boot 0x01E8CC10, 1056 bytes. */
typedef struct {
    char magic[4];
    char pad04[0x30];
    unsigned int sum;
    int version;
    unsigned int size;
    unsigned int packed;
    char pad44[0x7C];
} Header;

extern int D_01EF5CE4;                  /* handle of the open file */
extern unsigned int D_01EF5CE8;         /* packed bytes that are not requested yet */

extern int HIT_fopen_internal__FPCcT0(const char *filename, const char *mode);
extern int HIT_fread__FPvUiUiPi(void *dest, unsigned int size, unsigned int count, int handle);
extern void HIT_fseek__FPii9SEEKPARAM(int handle, int offset, int origin);
extern int HIT_freadAsync__FPvUiUiPi(void *dest, unsigned int size, unsigned int count, int handle);
extern void HIT_fclose__FPi(int handle);
extern void *MEM_memalign__FUiUi12MEMAssetTypePcUi(unsigned int alignment, unsigned int size, int type, char *name, unsigned int line);
extern void *MEM_malloc__FUi12MEMAssetTypePcUi(unsigned int size, int type, char *name, unsigned int line);
extern void MEM_free__FPvPcUi(void *block, char *name, unsigned int line);
extern unsigned int TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc(unsigned char *src, unsigned char *dest, unsigned int size,
                                                            unsigned int *sum, unsigned char *refill_at,
                                                            unsigned char *(*refill)(unsigned char *));
extern unsigned char *WAD_DecompCallback__FPUc(unsigned char *limit);
extern int higIoWaitAsync__FiPUi(int handle, unsigned int *result);
extern int MCPI_GetTheirMsgBoxId__Fv(void);
extern int MCPI_SendProgress__Fii(int box, int progress);
extern void WAD_OffsetsToPointers__FP10WAD_HEADER(Header *header);
extern void *PS2HEAP_Malloc__FUi(unsigned int size);
extern void PS2HEAP_Free__FPv(void *block);
extern void *memset(void *destination, int value, unsigned int size);
extern int memcmp(const void *a, const void *b, unsigned int size);

static __inline__ void Release(void *block)
{
    if (block)
        MEM_free__FPvPcUi(block, 0, 0);
}

int func_01E8CC10(const char *path, Header **output, char **arena, int mode)
{
    char buffer[0x800];
    Header *hdr;
    unsigned int sum;
    unsigned int read_bytes;
    char *dest;
    char *work;
    char *scratch;
    unsigned int result;

    D_01EF5CE4 = HIT_fopen_internal__FPCcT0(path, "rb");
    if (D_01EF5CE4 == 0)
        return 0;
    hdr = (Header *)buffer;
    memset(hdr, 0, sizeof(Header));
    if (HIT_fread__FPvUiUiPi(hdr, 0x800, 1, D_01EF5CE4) != 1 || memcmp(hdr, "HIG!", 4) != 0
        || hdr->version != 6) {
        HIT_fclose__FPi(D_01EF5CE4);
        return 0;
    }
    work = 0;
    if (mode == 1) {
        dest = (char *)*output;
        scratch = PS2HEAP_Malloc__FUi((hdr->packed + 0xC0 + 0x7FF) & ~0x7FF);
        if (scratch == 0)
            return 0;
    } else {
        if (arena != 0) {
            dest = *arena;
            work = dest + (hdr->size + 0xC0);
            *arena = (char *)(((unsigned int)work + 0x20000 + 0x13) & ~0xF);
        } else {
            dest = MEM_memalign__FUiUi12MEMAssetTypePcUi(0x40, hdr->size + 0xC0, 0x10, "SHARED/WAD/wadLoad.cpp", 0x134);
            work = MEM_malloc__FUi12MEMAssetTypePcUi(0x20800, 0, "SHARED/WAD/wadLoad.cpp", 0x13A);
        }
        if (dest == 0 || work == 0) {
            Release(work);
            Release(dest);
            HIT_fclose__FPi(D_01EF5CE4);
            return 0;
        }
        scratch = dest + (hdr->size + 0xC0) - hdr->packed + 0x20000;
        scratch = (char *)((unsigned int)scratch & ~0xF);
    }
    HIT_fseek__FPii9SEEKPARAM(D_01EF5CE4, 0, 2);
    *(Header *)dest = *hdr;
    if (HIT_fread__FPvUiUiPi(scratch, 1, 0x80000, D_01EF5CE4) == 0
        || HIT_freadAsync__FPvUiUiPi(scratch + 0x80000, 1, 0x80000, D_01EF5CE4) != 0) {
        Release(work);
        Release(dest);
        HIT_fclose__FPi(D_01EF5CE4);
        return 0;
    }
    D_01EF5CE8 = hdr->packed - 0x7FF40;
    result = TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc((unsigned char *)scratch + 0xC0, (unsigned char *)dest + 0xC0,
                                                      hdr->packed, &sum, (unsigned char *)scratch + 0x80000, WAD_DecompCallback__FPUc);
    if (higIoWaitAsync__FiPUi(D_01EF5CE4, &read_bytes) < 0) {
        Release(work);
        Release(dest);
        HIT_fclose__FPi(D_01EF5CE4);
        return 0;
    }
    MCPI_SendProgress__Fii(MCPI_GetTheirMsgBoxId__Fv(), 0);
    if (mode == 1) {
        PS2HEAP_Free__FPv(scratch);
    } else {
        if (arena == 0) {
            MEM_free__FPvPcUi(work, 0, 0);
            work = 0;
        }
        *output = (Header *)dest;
    }
    HIT_fclose__FPi(D_01EF5CE4);
    if (result != (*output)->size) {
        Release(work);
        Release(dest);
        return 0;
    }
    if ((*output)->sum != sum) {
        Release(work);
        Release(dest);
        return 0;
    }
    WAD_OffsetsToPointers__FP10WAD_HEADER(*output);
    Release(work);
    return 1;
}
