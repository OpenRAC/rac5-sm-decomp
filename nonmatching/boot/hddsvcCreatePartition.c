/*
 * USA SCUS_976.15 boot hddsvcCreatePartition at 0x01EC1548.
 * 556-byte retail body, measured with prodg2953 -O2 -G0 and the pinned GNU
 * assembler.
 * Isolated SN link produced 560 bytes with 57 differing words, first at +0x44.
 * The fixed-size close join improved the resulting layout. Revisit the
 * growing-partition retry join and decrement placement.
 */

extern int hddsvc_query_01EC1188(unsigned int *);
extern int func_1EC1488(char *path, unsigned int size);
extern int func_1EC14C8(int handle, unsigned int size);
extern int sceClose(unsigned int handle);

int hddsvcCreatePartition(char *path, unsigned int size, int mode)
{
    unsigned int space[4];
    unsigned int chunk;
    int fd = 0;
    int opened = 0;
    int result;

    result = hddsvc_query_01EC1188(space);
    if (result < 0)
        return result;
    if (size > space[0] || size > 0x1040000)
        return -28;
    if (size & 0x3ffff)
        return -0x419;

    chunk = space[2];
    switch (mode) {
    case 1:
        if (chunk < size)
            return -28;
        fd = func_1EC1488(path, size);
        if (fd < 0)
            return fd;
        goto close_fixed;
    case 2:
        while (size != 0) {
            if (!opened) {
                fd = func_1EC1488(path, 0x40000);
                opened = 1;
                if (fd < 0)
                    return fd;
            } else {
                result = func_1EC14C8(fd, 0x40000);
                if (result < 0)
                    return result;
            }
            size -= 0x40000;
        }
close_fixed:
        result = sceClose(fd);
        return result < 0 ? result : 0;
    default:
        while (size != 0 && chunk >= 0x40000) {
            if (size < chunk && chunk - size >= 0x40000 && chunk != 0x40000) {
                chunk >>= 1;
                continue;
            }

            if (!opened) {
                fd = func_1EC1488(path, chunk);
                if (fd >= 0) {
                    opened = 1;
                    size -= chunk;
                } else if (fd == -28) {
                    chunk >>= 1;
                } else {
                    return fd;
                }
            } else {
                result = func_1EC14C8(fd, chunk);
                if (result >= 0) {
                    size -= chunk;
                } else if (result == -28) {
                    chunk >>= 1;
                } else {
                    return result;
                }
            }
        }
        result = sceClose(fd);
        if (result < 0)
            return result;
        return chunk >= 0x40000 ? 0 : -28;
    }
}
