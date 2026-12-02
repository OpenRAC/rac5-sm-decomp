/* USA boot 0x01EC1778. Independently recovered partition extension paths.
 * With sdk991111sq and the pinned GNU assembler, the isolated SN link emits
 * 552 bytes against 540. The first difference is +0x4 in the saved-register order.
 * Reopen on a control-flow form that keeps the early query result in the
 * return register and preserves the later branch ordering.
 * Some add failures return without closing the descriptor, as in retail.
 */
extern int hddsvc_query_01EC1188(unsigned int *out);
extern int func_01EC14C8(int fd, unsigned int size);
extern int sceOpen(const unsigned char *path, int flags, ...);
extern int sceClose(int fd);
extern int sceIoctl2(int fd, unsigned int command, void *input,
                     unsigned int input_size, void *output, unsigned int output_size);

int hddsvcAddSpaceToPartition(const unsigned char *path, unsigned int size, int strategy)
{
    unsigned int space[3];
    unsigned int extent;
    int fd;
    int result;

    result = hddsvc_query_01EC1188(space);
    if (result < 0)
        return result;
    if (space[0] < size)
        return -28;
    if (size & 0x3ffff)
        return -1049;

    extent = space[2];
    fd = sceOpen(path, 3);
    if (fd < 0)
        return fd;

    result = sceIoctl2(fd, 0x6803, 0, 0, 0, 0);
    if (result < 0) {
        sceClose(fd);
        return result;
    }
    if ((unsigned int)(64 - result) < (size >> 18)) {
        sceClose(fd);
        return -28;
    }

    switch (strategy) {
    case 1:
        if (extent < size)
            return -28;
        result = func_01EC14C8(fd, size);
        if (result < 0)
            return result;
        return sceClose(fd);
    case 2:
        while (size != 0) {
            result = func_01EC14C8(fd, 0x40000);
            size -= 0x40000;
            if (result < 0)
                return result;
        }
        result = sceClose(fd);
        return result < 0 ? result : 0;
    default:
        while (size != 0 && extent >= 0x40000) {
            if (size < extent && extent - size >= 0x40000 && extent != 0x40000) {
                extent >>= 1;
            } else {
                result = func_01EC14C8(fd, extent);
                if (result >= 0)
                    size -= extent;
                else if (result == -28)
                    extent >>= 1;
                else
                    return result;
            }
        }
        result = sceClose(fd);
        if (result != 0)
            return result;
        return extent >= 0x40000 ? 0 : -28;
    }
}
