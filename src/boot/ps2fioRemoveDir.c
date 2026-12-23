/* RAC5 role
 * Symbol: ps2fioRemoveDir
 * Name: ps2fioRemoveDir
 * Kind: recovered
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Removes a directory through the device that owns its path.
 *   Copies the path, deletes the directory contents first, and then calls the
 *   rmdir entry of the device unless the path ends in a slash. Returns 0 or
 *   the negative error; -0x13 stands for a missing device and -0x30 for a
 *   missing device entry.
 * Evidence: The boot symbol table names this address. func_1EBB8C0 returns
 *   the device of a path in all ps2fio calls, and func_01EBAFB8 opens the
 *   directory, removes its entries and recurses into subdirectories.
 * Scope: SCUS_976.15, BOOT 0x01EBBFE0, one placement
 */

/* USA boot 0x01EBBFE0, 236 bytes. */
typedef struct fio_dev_s fio_dev_t;
struct fio_dev_s {
    unsigned int pad00[9];
    int (*remove)(char *);   /* +0x24 */
    int (*rmdir)(char *);    /* +0x28 */
    unsigned int pad2c[7];
    int (*op48)(void);       /* +0x48 */
    int (*op4c)(void);       /* +0x4C */
    int (*op50)(void);       /* +0x50 */
};

extern fio_dev_t *func_1EBB8C0(const char *);
extern int func_01EBAFB8(char *, fio_dev_t *);
extern char *strcpy(char *, const char *);
extern unsigned int strlen(const char *);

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
    if (d->op48 == 0)
        return -0x30;
    if (d->op4c == 0)
        return -0x30;
    if (d->op50 == 0)
        return -0x30;
    strcpy(buf, path);
    if (buf[strlen(buf) - 1] == '/') {
        r = func_01EBAFB8(buf, d);
        if (r < 0)
            return r;
    } else {
        r = func_01EBAFB8(buf, d);
        if (r < 0)
            return r;
        r = d->rmdir(buf);
        if (r < 0)
            return r;
    }
    return 0;
}
