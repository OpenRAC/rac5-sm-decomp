/* USA SCUS_976.15 boot: ps2fioVerifyDir, 0x01EBCD18.
 * Observed body: 212 bytes, followed by one alignment word (interval 216 bytes).
 * Measured 29 November 2026: all 212 body bytes are exact after independent
 * SN linking at the retail address under the ProDG ee-gcc2953 route
 * (-O2 -G0), with both the pinned GNU assembler (prodg2953) and the SN
 * assembler (prodg2953 as=ps2eeas). Not exact under pinned (192/212) or sdk991111.
 * The default tools are rebuilt, not hash-qualified. This is an unaccepted
 * witness: complete-program integration, boundaries, types and qualification
 * require separate review. No promotion or matching credit is claimed here.
 * Reconstructed from the retail boot. Looks up the device handle of two
 * paths, requires the getstat method on both and three methods on the first,
 * copies both paths into local 1 KiB buffers and calls the unnamed pairwise
 * check; the result is returned only when negative, otherwise 0.
 * The three method tests guard the whole call, with -0x30 as the single
 * fall-out return, and the result is clamped with if (r >= 0) r = 0.
 * Route: measured with `prodg2953 -O2 -G0`, the selector of the accepted
 * ps2fio siblings; config/cflags.txt has no entry for this file yet.
 */
typedef struct fio_dev_s fio_dev_t;
struct fio_dev_s {
    unsigned int pad00[18];
    int (*op48)(void);   /* +0x48 */
    int (*op4c)(void);   /* +0x4C */
    int (*op50)(void);   /* +0x50 */
    int (*getstat)(int, void *);   /* +0x54 */
};

extern fio_dev_t *func_1EBB8C0(const char *);
extern char *strcpy(char *, const char *);
extern int func_1EBB6F8(char *, char *, fio_dev_t *, fio_dev_t *);

int ps2fioVerifyDir(const char *a, const char *b)
{
    char bufa[1024];
    char bufb[1024];
    fio_dev_t *da;
    fio_dev_t *db;
    int r;

    da = func_1EBB8C0(a);
    if (da == 0)
        return -0x13;
    if (da->getstat == 0)
        return -0x30;
    db = func_1EBB8C0(b);
    if (db == 0)
        return -0x13;
    if (db->getstat == 0)
        return -0x30;
    strcpy(bufa, a);
    strcpy(bufb, b);
    if (da->op48 != 0 && da->op4c != 0 && da->op50 != 0) {
        r = func_1EBB6F8(bufa, bufb, da, db);
        if (r >= 0)
            r = 0;
        return r;
    }
    return -0x30;
}
