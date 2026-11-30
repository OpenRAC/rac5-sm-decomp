/* USA SCUS_976.15 boot: ps2fioCopyFile, 0x01EBCA70.
 * Observed body: 380 bytes, followed by one alignment word (interval 384 bytes).
 * Not exact; no complete-program gate, promotion or C matching credit.
 * Measured 29 November 2026 after independent SN linking at the retail address: compiled 380 bytes under
 * prodg2953, 246/380 equal positions, first difference at byte 8; prodg2953 as=ps2eeas
 * 247/380; pinned 219/380; sdk991111 222/380. The frame size (0x4C0) and
 * control flow match retail.
 * Reconstructed from the retail boot. Rejects a zero or non-4 KiB-aligned
 * size argument (-0x403), resolves the two device handles, checks the
 * required method pointers (-0x30), reads the status of the first path,
 * records its size in the copy-status global, copies the second path into a
 * local buffer, calls the unnamed path/space helpers and the unnamed copy
 * worker, then clears the status and returns the worker result clamped to 0.
 * Remaining difference: retail keeps the status-global base in s3 and the
 * flags argument in s4 (ours has them swapped), orders the status stores as
 * 8, 0x10, then 0, and leaves two unfilled delay-slot nops (after the strcpy
 * call and after the final bltz) that our scheduling fills. Tried source store
 * orders, a local status pointer, ternary versus early-return tail, declaration
 * order. Reopen with a source shape that makes the flags value allocate after
 * the global base register.
 * Route: measured with `prodg2953 -O2 -G0`, the selector of the accepted
 * ps2fio siblings; config/cflags.txt has no entry for this file yet.
 */
typedef struct fio_dev_s fio_dev_t;
struct fio_dev_s {
    unsigned int pad00[4];
    int (*op10)(void);   /* +0x10 */
    int (*op14)(void);   /* +0x14 */
    int (*op18)(void);   /* +0x18 */
    int (*op1c)(void);   /* +0x1C */
    int (*op20)(void);   /* +0x20 */
    unsigned int pad24[12];
    int (*getstat)(int, void *);   /* +0x54 */
};

typedef struct {
    unsigned int pad[2];
    unsigned int size;
    unsigned char rest[52];
} fio_stat_t;

typedef struct {
    int active;
    int pad04;
    unsigned long zero;
    unsigned long size;
} copy_status_t;

extern copy_status_t sCopyStatus;
extern fio_dev_t *func_1EBB8C0(int);
extern char *strcpy(char *, const char *);
extern int ps2fioGetStat(int, void *);
extern int func_1EBAE98(int);
extern void func_1EBAF00(char *, int);
extern int func_1EBB290(int, char *, fio_dev_t *, fio_dev_t *, int, int);

int ps2fioCopyFile(int a, const char *b, int c, int flags)
{
    char buf[1024];
    fio_stat_t st;
    fio_dev_t *da;
    fio_dev_t *db;
    int r;

    if (flags == 0 || (flags & 0xFFF) != 0)
        return -0x403;
    da = func_1EBB8C0(a);
    if (da == 0)
        return -0x13;
    db = func_1EBB8C0((int)b);
    if (db == 0)
        return -0x13;
    if (da->op10 == 0 || da->op14 == 0 || da->op20 == 0 || da->getstat == 0
        || db->op10 == 0 || db->op18 == 0 || db->op20 == 0)
        return -0x30;
    r = ps2fioGetStat(a, &st);
    if (r >= 0) {
        sCopyStatus.zero = 0;
        sCopyStatus.size = st.size;
        sCopyStatus.active = 1;
        strcpy(buf, b);
        func_1EBAF00(buf, func_1EBAE98(a));
        r = func_1EBB290(a, buf, da, db, c, flags);
        if (r >= 0) {
            sCopyStatus.active = 0;
            return 0;
        }
    }
    sCopyStatus.active = 0;
    return r;
}
