/* RAC5 role
 * Symbol: func_01EC1188
 * Name: MeasureDiskFreeSpace
 * Kind: descriptive
 * Subsystem: Hard disk / Partitions
 * Confidence: high
 * Behavior: Fills a record with the free, total and largest-partition sector
 *   counts of the hard disk. Adds up the partitions listed by the device
 *   directory, then the largest aligned partition sizes that still fit behind
 *   them. Returns 0 or a negative error.
 * Evidence: hddsvcGetFreeSpace and hddsvcCreatePartition call this body.
 *   sceDevctl commands 0x4802 and 0x4801 supply the total and the limit. An
 *   entry of type 0 counts as free space.
 * Scope: SCUS_976.15, BOOT 0x01EC1188, one placement
 */

/* USA boot 0x01EC1188, 428 bytes. The search for the first partition size does
 * not end for a limit above 0x80000000, as in the original.
 */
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
