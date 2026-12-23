/* RAC5 role
 * Symbol: hddsvcCreatePartition
 * Name: hddsvcCreatePartition
 * Kind: recovered
 * Subsystem: Hard disk / Partitions
 * Confidence: high
 * Behavior: Creates a hard disk partition of a given size, which must be a
 *   multiple of 0x40000 sectors, at most 0x1040000 and at most the free space.
 *   Mode 1 uses one piece and mode 2 adds pieces of 0x40000. Any other mode
 *   starts with the largest partition size and halves the piece whenever the
 *   remaining size is small enough or the disk refuses it. Returns 0 after the
 *   partition is closed, a negative error code otherwise, and -28 when no
 *   piece size was left.
 * Evidence: The boot symbol table names this address. func_01EC1188 measures
 *   the free space, func_01EC1488 opens a new partition of a given size and
 *   func_01EC14C8 extends an open one. Error codes are passed on unchanged
 *   from these calls and from sceClose.
 * Scope: SCUS_976.15, BOOT 0x01EC1548, one placement
 */

/* USA boot 0x01EC1548, 556 bytes. */
extern int func_01EC1188(unsigned int *out);
extern int func_01EC1488(char *path, unsigned int size);
extern int func_01EC14C8(int fd, unsigned int size);
extern int sceClose(int fd);

int hddsvcCreatePartition(char *path, unsigned int size, int mode)
{
    unsigned int space[3];
    unsigned int chunk;
    int fd = 0;
    int opened = 0;
    int result;

    result = func_01EC1188(space);
    if (result < 0)
        return result;
    if (size > space[0] || size > 0x1040000)
        return -28;
    if (size & 0x3FFFF)
        return -0x419;

    chunk = space[2];
    switch (mode) {
    case 1:
        if (size > chunk)
            return -28;
        fd = func_01EC1488(path, size);
        if (fd < 0)
            return fd;
        goto close;
    case 2:
        while (size != 0) {
            if (!opened) {
                fd = func_01EC1488(path, 0x40000);
                if (fd < 0)
                    return fd;
                opened = 1;
            } else {
                result = func_01EC14C8(fd, 0x40000);
                if (result < 0)
                    return result;
            }
            size -= 0x40000;
        }
    close:
        result = sceClose(fd);
        if (result < 0)
            return result;
        return 0;
    default:
        while (size != 0 && chunk >= 0x40000) {
            if (size < chunk && chunk - size >= 0x40000 && chunk != 0x40000) {
                chunk >>= 1;
                continue;
            }
            if (!opened) {
                fd = func_01EC1488(path, chunk);
                if (fd < 0) {
                    if (fd == -28) {
                        chunk >>= 1;
                        continue;
                    }
                    return fd;
                }
                opened = 1;
                size -= chunk;
                continue;
            } else {
                result = func_01EC14C8(fd, chunk);
                if (result < 0) {
                    if (result != -28)
                        return result;
                } else {
                    size -= chunk;
                    continue;
                }
            }
            chunk >>= 1;
        }
        result = sceClose(fd);
        if (result >= 0)
            return chunk >= 0x40000 ? 0 : -28;
        return result;
    }
}
