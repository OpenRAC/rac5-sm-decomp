/* RAC5 role
 * Symbol: ps2fioFileCompare
 * Name: ps2fioFileCompare
 * Kind: recovered
 * Subsystem: File I/O / Devices
 * Confidence: high
 * Behavior: Compares two files block by block with one caller buffer whose
 *   two halves hold the two sides. It rejects a size that is zero or not a
 *   multiple of 0x1000 with -0x403, a path without a device with -0x13 and a
 *   device without open, read or close entries with -0x30. Different read
 *   counts or contents give -0x40C, read and close errors are returned
 *   unchanged, and equal files give 0.
 * Evidence: The boot symbol table names this address. ps2fioOpen,
 *   ps2fioRead, ps2fioClose and memcmp do the work, and func_1EBB8C0 finds the
 *   device of a path. When the contents differ both files stay open. The name
 *   of func_1EBB8C0 is unknown.
 * Scope: SCUS_976.15, BOOT 0x01EBCDF0, one placement
 */

/* USA boot 0x01EBCDF0, 528 bytes. */
typedef struct fio_dev_s fio_dev_t;
struct fio_dev_s {
    unsigned int pad00[4];
    int (*open)(const char *, int, int);   /* +0x10 */
    int (*read)(int, void *, int);         /* +0x14 */
    unsigned int pad18[2];
    int (*close)(int);                     /* +0x20 */
};

extern fio_dev_t *func_1EBB8C0(const char *);
extern int ps2fioOpen(const char *path, int flags, int mode);
extern int ps2fioRead(int fd, void *buffer, unsigned int count);
extern int ps2fioClose(int fd);
extern int memcmp(const void *, const void *, unsigned int);

int ps2fioFileCompare(const char *left, const char *right, char *buffer, int size)
{
    fio_dev_t *d;
    char *right_buffer;
    int left_fd;
    int right_fd;
    int left_count;
    int n;

    if (size == 0 || (size & 0xFFF) != 0)
        return -0x403;

    d = func_1EBB8C0(left);
    if (d == 0)
        return -0x13;
    if (d->open == 0)
        return -0x30;
    if (d->read == 0)
        return -0x30;
    if (d->close == 0)
        return -0x30;

    d = func_1EBB8C0(right);
    if (d == 0)
        return -0x13;
    if (d->open == 0)
        return -0x30;
    if (d->read == 0)
        return -0x30;
    if (d->close == 0)
        return -0x30;

    left_fd = ps2fioOpen(left, 1, 0);
    if (left_fd < 0)
        return left_fd;
    right_fd = ps2fioOpen(right, 1, 0);
    if (right_fd < 0) {
        ps2fioClose(left_fd);
        return right_fd;
    }

    right_buffer = buffer + size / 2;
    do {
        left_count = ps2fioRead(left_fd, buffer, size / 2);
        if (left_count < 0) {
            ps2fioClose(left_fd);
            ps2fioClose(right_fd);
            return left_count;
        }
        n = ps2fioRead(right_fd, right_buffer, size / 2);
        if (n < 0) {
            ps2fioClose(left_fd);
            ps2fioClose(right_fd);
            return n;
        }
        if (left_count != n) {
            ps2fioClose(left_fd);
            ps2fioClose(right_fd);
            return -0x40C;
        }
        /* Both files stay open when the contents differ. */
        if (memcmp(buffer, right_buffer, n) != 0)
            return -0x40C;
    } while (n > 0);

    n = ps2fioClose(left_fd);
    if (n < 0) {
        ps2fioClose(right_fd);
        return n;
    }
    n = ps2fioClose(right_fd);
    if (n < 0)
        return n;
    return 0;
}
