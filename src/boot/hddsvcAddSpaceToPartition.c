/* RAC5 role
 * Symbol: hddsvcAddSpaceToPartition
 * Name: hddsvcAddSpaceToPartition
 * Kind: recovered
 * Subsystem: Hard disk / Partitions
 * Confidence: high
 * Behavior: Enlarges a partition by a size that must be a multiple of
 *   0x40000. It fails with -28 when the free space or the number of remaining
 *   sub-partitions (64 at most) is too small. Mode 1 adds one piece and needs
 *   a free block of that size, mode 2 adds pieces of 0x40000, and any other
 *   mode adds the largest pieces that fit, halving the piece when the disk is
 *   full. Returns 0 or a negative error; some errors return without closing
 *   the partition.
 * Evidence: The boot symbol table names this address. func_01EC1188 fills
 *   the free-space record, func_01EC14C8 adds one piece to the open partition,
 *   and command 0x6803 of sceIoctl2 returns the number that is subtracted from
 *   64. That the size unit is a 512-byte sector is not shown by this code.
 * Scope: SCUS_976.15, BOOT 0x01EC1778, one placement
 */

/* USA boot 0x01EC1778, 540 bytes. */
extern int func_01EC1188(unsigned int *out);
extern int func_01EC14C8(int fd, unsigned int size);
extern int sceOpen(const unsigned char *path, int flags, ...);
extern int sceClose(int fd);
extern int sceIoctl2(int fd, unsigned int command, void *input,
                     unsigned int input_size, void *output, unsigned int output_size);

int hddsvcAddSpaceToPartition(const unsigned char *path, unsigned int size, int mode)
{
    unsigned int space[3];
    unsigned int chunk;
    int fd;
    int used;
    int result;

    result = func_01EC1188(space);
    if (result < 0)
        return result;
    if (space[0] < size)
        return -28;
    if (size & 0x3FFFF)
        return -0x419;

    chunk = space[2];
    fd = sceOpen(path, 3);
    if (fd < 0)
        return fd;
    used = sceIoctl2(fd, 0x6803, 0, 0, 0, 0);
    if (used < 0) {
        sceClose(fd);
        return used;
    }
    if (64 - used < size >> 18) {
        sceClose(fd);
        return -28;
    }

    switch (mode) {
    case 1:
        if (size <= chunk) {
            result = func_01EC14C8(fd, size);
            if (result < 0)
                return result;
            return sceClose(fd);
        }
        return -28;
        result = func_01EC14C8(fd, size);
        if (result < 0)
            return result;
        return sceClose(fd);
    case 2:
        while (size != 0) {
            result = func_01EC14C8(fd, 0x40000);
            if (result < 0)
                return result;
            size -= 0x40000;
        }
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
            result = func_01EC14C8(fd, chunk);
            if (result < 0) {
                if (result == -28) {
                    chunk >>= 1;
                    continue;
                }
                return result;
            }
            size -= chunk;
        }
        result = sceClose(fd);
        if (result != 0)
            return result;
        return chunk >= 0x40000 ? 0 : -28;
    }
}
