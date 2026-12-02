/* Partition extension at USA boot 0x01EC1778, with independent result lifetimes.
 * The sdk991111sq isolated SN link emits 564 bytes against 540 and differs
 * first at +0x10. This variant recovers the first four words, then diverges
 * in the save order and adds more differences in the control-flow layout.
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
    int slots;
    int query = hddsvc_query_01EC1188(space);

    if (query < 0)
        return query;
    if (space[0] < size)
        return -28;
    if (size & 0x3ffff)
        return -1049;

    extent = space[2];
    fd = sceOpen(path, 3);
    if (fd < 0)
        return fd;

    slots = sceIoctl2(fd, 0x6803, 0, 0, 0, 0);
    if (slots < 0) {
        sceClose(fd);
        return slots;
    }
    if ((unsigned int)(64 - slots) < (size >> 18)) {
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
