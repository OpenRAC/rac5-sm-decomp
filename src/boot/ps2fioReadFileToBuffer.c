/* USA boot 01EBCBF0.
 * Isolated sdk991111sq -O2 -G0 SN link reproduces all 152 body bytes.
 * Zero and non-2048-byte-aligned sizes return -0x403 before opening. A close
 * error supersedes a successful read only.
 */
extern int ps2fioOpen(const char *path, int flags, int mode);
extern int ps2fioRead(int fd, void *buffer, unsigned int count);
extern int ps2fioClose(int fd);

int ps2fioReadFileToBuffer(const char *path, void *buffer, int size)
{
    int fd;
    int bytes;
    int close_result;

    if (size == 0 || (size & 0x7FF) != 0)
        return -0x403;
    fd = ps2fioOpen(path, 1, 0);
    if (fd < 0)
        return fd;
    bytes = ps2fioRead(fd, buffer, size);
    if (bytes >= 0) {
        close_result = ps2fioClose(fd);
        return close_result < 0 ? close_result : bytes;
    }
    ps2fioClose(fd);
    return bytes;
}
