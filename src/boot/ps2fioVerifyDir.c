/* RAC5 role
 * Symbol: ps2fioVerifyDir
 * Name: ps2fioVerifyDir
 * Kind: recovered
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Compares two directories. Requires a device with a status entry for
 *   both paths and directory entries for the first one, copies both paths and
 *   starts the comparison. Returns 0 or the negative error; -0x13 stands for a
 *   missing device and -0x30 for a missing entry.
 * Evidence: The boot symbol table names this address. func_01EBB6F8 receives
 *   the two path copies and both devices.
 * Scope: SCUS_976.15, BOOT 0x01EBCD18, one placement
 */

/* USA boot 0x01EBCD18, 212 bytes. The device entries stand at offsets 0x48 to
 * 0x54.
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
extern int func_01EBB6F8(char *, char *, fio_dev_t *, fio_dev_t *);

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
        r = func_01EBB6F8(bufa, bufb, da, db);
        if (r >= 0)
            r = 0;
        return r;
    }
    return -0x30;
}
