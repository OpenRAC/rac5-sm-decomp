/* USA SCUS_976.15 boot: ps2fioRemoveDir, 0x01EBBFE0.
 * Observed body: 236 bytes (interval 240, one alignment word follows).
 * Measured 29 November 2026: not exact. Best form compiles to 236 bytes
 * (59 instructions, same count as retail); under prodg2953 and prodg2953 as=ps2eeas
 * 198/236 bytes equal, first difference at byte 136; under pinned and
 * gnu-ee-trial 186/236 (first=0); sdk991111 146/236.
 * Not exact; no complete-program gate, promotion or C matching credit.
 * Reconstructed from the retail boot. Looks up the device for the path,
 * fails with -0x13 if none and -0x30 if any of five device entry points
 * (remove, rmdir and three more) is missing, copies the path to a 1 KB stack
 * buffer, and calls an unnamed per-path check. A path ending in '/' stops
 * after the check, otherwise the device rmdir entry point runs on the copy.
 * Negative results are returned, success is 0.
 * Remaining difference: retail copies each call result into a second register
 * before testing it and orders the trailing-slash block first with likely
 * branches; the compiled form schedules the second call block earlier and
 * uses a different compare sequence. Reopen if a source shape giving that
 * result copy is found.
 * Route: measured with `prodg2953 -O2 -G0`, the selector of the accepted
 * ps2fio siblings; config/cflags.txt has no entry for this file yet.
 */
typedef struct fio_dev_s fio_dev_t;
struct fio_dev_s {
    unsigned int pad00[9];
    int (*remove)(char *);   /* +0x24 */
    int (*rmdir)(char *);    /* +0x28 */
    unsigned int pad2c[7];
    int (*f48)(void);        /* +0x48 */
    int (*f4c)(void);        /* +0x4C */
    int (*f50)(void);        /* +0x50 */
};

extern fio_dev_t *func_1EBB8C0(const char *);
extern int func_1EBAFB8(char *, fio_dev_t *);
extern char *strcpy(char *, const char *);
extern int strlen(const char *);

int ps2fioRemoveDir(char *path)
{
    char buf[1024];
    fio_dev_t *d = func_1EBB8C0(path);
    int r;

    if (d == 0)
        return -0x13;
    if (d->remove == 0)
        return -0x30;
    if (d->rmdir == 0)
        return -0x30;
    if (d->f48 == 0)
        return -0x30;
    if (d->f4c == 0)
        return -0x30;
    if (d->f50 == 0)
        return -0x30;
    strcpy(buf, path);
    if (buf[strlen(buf) - 1] == '/') {
        r = func_1EBAFB8(buf, d);
        if (r >= 0)
            return 0;
        return r;
    }
    r = func_1EBAFB8(buf, d);
    if (r >= 0) {
        r = d->rmdir(buf);
        if (r >= 0)
            return 0;
    }
    return r;
}
