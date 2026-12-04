typedef struct {
    char name[6];
} HddDeviceName;

typedef struct {
    unsigned int partition_type;
    unsigned int field04;
    unsigned int sectors;
    unsigned char other[0x144];
} PartitionEntry;

extern const HddDeviceName D_01F262A8;
extern void *memset(void *, int, unsigned int);
extern int sceDevctl(const char *, int, void *, int, void *, int);
extern int sceDopen(const char *);
extern int sceDread(int, void *);
extern int sceDclose(int);

/* Accumulate the space reported by the HDD directory and its trailing gap. */
int func_01EC1188(unsigned int *out)
{
    PartitionEntry entry;
    HddDeviceName device = D_01F262A8;
    unsigned int used = 0;
    unsigned int size;
    int handle;
    int result;

    memset(out, 0, 12);
    out[1] = sceDevctl(device.name, 0x4802, 0, 0, 0, 0);
    out[2] = sceDevctl(device.name, 0x4801, 0, 0, 0, 0);
    handle = sceDopen(device.name);
    if (handle < 0)
        return handle;

    while ((result = sceDread(handle, &entry)) > 0) {
        used += entry.sectors;
        if (entry.partition_type == 0)
            out[0] += entry.sectors;
    }
    if (result < 0)
        return result;

    result = sceDclose(handle);
    if (result < 0)
        return result;

    do {
        /* The power-of-two search can wrap and stall for an oversized limit. */
        for (size = 0x40000; size < out[2];)
            size <<= 1;
        size = out[2];

        for (; size >= 0x40000; size >>= 1) {
            if (used % size == 0 && used + size < out[1]) {
                out[0] += size;
                used += size;
                break;
            }
        }
    } while (size >= 0x40000);

    return 0;
}
