/*
 * USA SCUS_976.15 boot ps2fioFileCompare at 0x01EBCDF0.
 * 528-byte retail body, measured with prodg2953 -O2 -G0 and the pinned GNU
 * assembler.
 * Isolated SN link produced 528 bytes with 45 differing words, first at +0x70.
 * The full body differs at the first method guard. Revisit its shared failure
 * join and lifetimes of the buffer midpoint and read size.
 */

typedef struct {
    unsigned int reserved00[4];
    int (*open)(const char *, int, int);
    int (*read)(int, void *, int);
    unsigned int reserved18[2];
    int (*close)(int);
} FioDevice;

extern FioDevice *ps2fio_get_handle(const char *path);
extern int ps2fioOpen(const char *path, int flags, int mode);
extern int ps2fioRead(int handle, void *buffer, int size);
extern int ps2fioClose(int handle);
extern int memcmp(const void *, const void *, unsigned int);

int ps2fioFileCompare(const char *left, const char *right, void *buffer, int size)
{
    FioDevice *device;
    int left_fd, right_fd;
    int half, left_count, right_count;
    char *right_buffer;

    if (size == 0 || (size & 0xfff) != 0)
        return -0x403;

    device = ps2fio_get_handle(left);
    if (!device)
        return -0x13;
    if (!device->open || !device->read || !device->close)
        return -0x30;

    device = ps2fio_get_handle(right);
    if (!device)
        return -0x13;
    if (!device->open || !device->read || !device->close)
        return -0x30;

    left_fd = ps2fioOpen(left, 1, 0);
    if (left_fd < 0)
        return left_fd;
    right_fd = ps2fioOpen(right, 1, 0);
    if (right_fd < 0) {
        ps2fioClose(left_fd);
        return right_fd;
    }

    half = size / 2;
    right_buffer = (char *)buffer + half;
    do {
        left_count = ps2fioRead(left_fd, buffer, half);
        if (left_count < 0) {
            ps2fioClose(left_fd);
            ps2fioClose(right_fd);
            return left_count;
        }
        right_count = ps2fioRead(right_fd, right_buffer, half);
        if (right_count < 0) {
            ps2fioClose(left_fd);
            ps2fioClose(right_fd);
            return right_count;
        }
        if (left_count != right_count) {
            ps2fioClose(left_fd);
            ps2fioClose(right_fd);
            return -0x40c;
        }
        /* Retail leaves both handles open on a content mismatch. */
        if (memcmp(buffer, right_buffer, (unsigned int)right_count) != 0)
            return -0x40c;
    } while (right_count > 0);

    right_count = ps2fioClose(left_fd);
    if (right_count < 0) {
        ps2fioClose(right_fd);
        return right_count;
    }
    right_count = ps2fioClose(right_fd);
    return right_count < 0 ? right_count : 0;
}
