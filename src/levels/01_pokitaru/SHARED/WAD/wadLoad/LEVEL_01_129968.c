/* RAC5 role
 * Symbol: func_129968
 * Name: LoadWadFile
 * Kind: descriptive
 * Subsystem: Files / WAD loading
 * Confidence: high
 * Behavior: Loads a packed WAD file and unpacks it. The first sector must
 *   start with the magic text HIG! and hold version 6. In mode 1 the output is
 *   the caller's buffer and the packed data gets a heap buffer; otherwise the
 *   output comes from the caller's arena or from a new allocation, and the
 *   packed data is read in near its end. The data is read in pieces, the rest
 *   through the callback func_129888 while func_10FDE0 unpacks. Progress is
 *   sent, the file is closed, and the unpacked size and checksum must agree
 *   with the header. On success the tables are relocated by func_129768 and
 *   the result is 1; any failure releases the buffers and gives 0.
 * Evidence: It is called by the named wrapper WAD_Load(char const *,
 *   WAD_HEADER **, unsigned char **), the allocation name string is
 *   SHARED/WAD/wadLo..., and func_10FDE0 is a copy of TJZIP_Decompress. The
 *   arithmetic fixes the header fields for checksum, version, size and packed
 *   size.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x129968; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x129968 */
typedef struct {
    char magic[4];
    char pad04[0x30];
    unsigned int sum;
    int version;
    unsigned int size;
    unsigned int packed;
    char pad44[0x7C];
} Header;

extern void *D_00206E7C;
extern int D_00206E80;
extern char D_00217F48[];
extern char D_00217F50[];
extern char D_00217F58[];

extern void *func_119E40(const char *path, const char *mode);
extern int func_119FF0(void *dest, int size, int count, void *file);
extern int func_119FA8(void *file, int offset, int origin);
extern int func_11A0C8(void *dest, int size, int count, void *file);
extern int func_11A148(void *file);
extern void *func_10F6F0(int alignment, int size, int flags, const char *name, int line);
extern void *func_10F7A0(int size, int flags, const char *name, int line);
extern void func_10F828(void *p, int a, int b);
extern unsigned int func_10FDE0(void *src, void *dest, int size, unsigned int *sum, void *work, void (*refill)(void));
extern void func_129888(void);
extern int func_029750(void *file, void *info);
extern int func_029FB0(void);
extern void func_129768(Header *header);
extern void *PS2HEAP_Malloc__FUi(unsigned int size);
extern void PS2HEAP_Free__FPv(void *p);
extern int MCPI_SendProgress__Fii(int box, int progress);
extern void *memset(void *p, int c, unsigned int n);
extern int memcmp(const void *a, const void *b, unsigned int n);

static __inline__ void Release(void *p)
{
    if (p != 0)
        func_10F828(p, 0, 0);
}

int func_129968(const char *path, Header **output, char **arena, int mode)
{
    char buffer[0x800];
    Header *hdr;
    unsigned int sum;
    int info;
    char *dest;
    char *work;
    char *scratch;
    unsigned int result;

    D_00206E7C = func_119E40(path, D_00217F48);
    if (D_00206E7C == 0)
        return 0;
    hdr = (Header *)buffer;
    memset(hdr, 0, sizeof(Header));
    if (func_119FF0(hdr, 0x800, 1, D_00206E7C) != 1 || memcmp(hdr, D_00217F50, 4) != 0
        || hdr->version != 6) {
        func_11A148(D_00206E7C);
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
            dest = func_10F6F0(0x40, hdr->size + 0xC0, 0x10, D_00217F58, 0x134);
            work = func_10F7A0(0x20800, 0, D_00217F58, 0x13A);
        }
        if (dest == 0 || work == 0) {
            Release(work);
            Release(dest);
            func_11A148(D_00206E7C);
            return 0;
        }
        scratch = dest + (hdr->size + 0xC0) - hdr->packed + 0x20000;
        scratch = (char *)((unsigned int)scratch & ~0xF);
    }
    func_119FA8(D_00206E7C, 0, 2);
    *(Header *)dest = *hdr;
    if (func_119FF0(scratch, 1, 0x80000, D_00206E7C) == 0
        || func_11A0C8(scratch + 0x80000, 1, 0x80000, D_00206E7C) != 0) {
        Release(work);
        Release(dest);
        func_11A148(D_00206E7C);
        return 0;
    }
    D_00206E80 = hdr->packed - 0x7FF40;
    result = func_10FDE0(scratch + 0xC0, dest + 0xC0, hdr->packed, &sum, scratch + 0x80000, func_129888);
    if (func_029750(D_00206E7C, &info) < 0) {
        Release(work);
        Release(dest);
        func_11A148(D_00206E7C);
        return 0;
    }
    MCPI_SendProgress__Fii(func_029FB0(), 0);
    if (mode == 1) {
        PS2HEAP_Free__FPv(scratch);
    } else {
        if (arena == 0) {
            func_10F828(work, 0, 0);
            work = 0;
        }
        *output = (Header *)dest;
    }
    func_11A148(D_00206E7C);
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
    func_129768(*output);
    Release(work);
    return 1;
}
