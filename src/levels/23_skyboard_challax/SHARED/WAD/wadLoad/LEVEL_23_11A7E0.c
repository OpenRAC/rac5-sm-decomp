/* RAC5 role
 * Symbol: func_11A7E0
 * Name: LoadWadFile
 * Kind: descriptive
 * Subsystem: Files / WAD loading
 * Confidence: high
 * Behavior: Loads a packed WAD file and unpacks it. The first sector must
 *   start with the magic text HIG! and hold version 6. In mode 1 the output is
 *   the caller's buffer and the packed data gets a heap buffer; otherwise the
 *   output comes from the caller's arena or from a new allocation, and the
 *   packed data is read in near its end. The data is read in pieces, the rest
 *   through the callback func_11A700 while func_102608 unpacks. Progress is
 *   sent, the file is closed, and the unpacked size and checksum must agree
 *   with the header. On success the tables are relocated by func_11A5E0 and
 *   the result is 1; any failure releases the buffers and gives 0.
 * Evidence: It is called by the named wrapper WAD_Load(char const *,
 *   WAD_HEADER **, unsigned char **), the allocation name string is
 *   SHARED/WAD/wadLo..., and func_102608 is a copy of TJZIP_Decompress. The
 *   arithmetic fixes the header fields for checksum, version, size and packed
 *   size.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x11A7E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x11A7E0 */
typedef struct {
    char magic[4];
    char pad04[0x30];
    unsigned int sum;
    int version;
    unsigned int size;
    unsigned int packed;
    char pad44[0x7C];
} Header;

extern void *D_001DA27C;
extern int D_001DA280;
extern char D_001EB0C8[];
extern char D_001EB0D0[];
extern char D_001EB0D8[];

extern void *func_10B3A8(const char *path, const char *mode);
extern int func_10B558(void *dest, int size, int count, void *file);
extern int func_10B510(void *file, int offset, int origin);
extern int func_10B630(void *dest, int size, int count, void *file);
extern int func_10B6B0(void *file);
extern void *func_101F18(int alignment, int size, int flags, const char *name, int line);
extern void *func_101FC8(int size, int flags, const char *name, int line);
extern void func_102050(void *p, int a, int b);
extern unsigned int func_102608(void *src, void *dest, int size, unsigned int *sum, void *work, void (*refill)(void));
extern void func_11A700(void);
extern int func_0272C0(void *file, void *info);
extern int func_027B20(void);
extern void func_11A5E0(Header *header);
extern void *PS2HEAP_Malloc__FUi(unsigned int size);
extern void PS2HEAP_Free__FPv(void *p);
extern int MCPI_SendProgress__Fii(int box, int progress);
extern void *memset(void *p, int c, unsigned int n);
extern int memcmp(const void *a, const void *b, unsigned int n);

static __inline__ void Release(void *p)
{
    if (p != 0)
        func_102050(p, 0, 0);
}

int func_11A7E0(const char *path, Header **output, char **arena, int mode)
{
    char buffer[0x800];
    Header *hdr;
    unsigned int sum;
    int info;
    char *dest;
    char *work;
    char *scratch;
    unsigned int result;

    D_001DA27C = func_10B3A8(path, D_001EB0C8);
    if (D_001DA27C == 0)
        return 0;
    hdr = (Header *)buffer;
    memset(hdr, 0, sizeof(Header));
    if (func_10B558(hdr, 0x800, 1, D_001DA27C) != 1 || memcmp(hdr, D_001EB0D0, 4) != 0
        || hdr->version != 6) {
        func_10B6B0(D_001DA27C);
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
            dest = func_101F18(0x40, hdr->size + 0xC0, 0x10, D_001EB0D8, 0x134);
            work = func_101FC8(0x20800, 0, D_001EB0D8, 0x13A);
        }
        if (dest == 0 || work == 0) {
            Release(work);
            Release(dest);
            func_10B6B0(D_001DA27C);
            return 0;
        }
        scratch = dest + (hdr->size + 0xC0) - hdr->packed + 0x20000;
        scratch = (char *)((unsigned int)scratch & ~0xF);
    }
    func_10B510(D_001DA27C, 0, 2);
    *(Header *)dest = *hdr;
    if (func_10B558(scratch, 1, 0x80000, D_001DA27C) == 0
        || func_10B630(scratch + 0x80000, 1, 0x80000, D_001DA27C) != 0) {
        Release(work);
        Release(dest);
        func_10B6B0(D_001DA27C);
        return 0;
    }
    D_001DA280 = hdr->packed - 0x7FF40;
    result = func_102608(scratch + 0xC0, dest + 0xC0, hdr->packed, &sum, scratch + 0x80000, func_11A700);
    if (func_0272C0(D_001DA27C, &info) < 0) {
        Release(work);
        Release(dest);
        func_10B6B0(D_001DA27C);
        return 0;
    }
    MCPI_SendProgress__Fii(func_027B20(), 0);
    if (mode == 1) {
        PS2HEAP_Free__FPv(scratch);
    } else {
        if (arena == 0) {
            func_102050(work, 0, 0);
            work = 0;
        }
        *output = (Header *)dest;
    }
    func_10B6B0(D_001DA27C);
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
    func_11A5E0(*output);
    Release(work);
    return 1;
}
