/* RAC5 role
 * Symbol: func_01EBE9C0
 * Name: ReadHardDiskDirectory
 * Kind: descriptive
 * Subsystem: Hard disk / Device operations
 * Confidence: high
 * Behavior: Reads up to the given number of entries of an open hard disk
 *   directory into an array. Returns the number read, less at the end of the
 *   directory, or a negative error.
 * Evidence: hdddrvRegisterDevice stores this address in the directory read
 *   slot of the hard disk driver. The body calls sceDread once per entry. Each
 *   entry takes 324 bytes, the status words and a name.
 * Scope: SCUS_976.15, BOOT 0x01EBE9C0, one placement
 */

/* USA boot 0x01EBE9C0, 120 bytes. */
typedef struct {
    unsigned char status[64];
    char name[260];
} DirectoryEntry;

extern int sceDread(int fd, void *buf);

int func_01EBE9C0(int fd, void *entry, int size)
{
    DirectoryEntry *out = entry;
    int count;
    int result;

    for (count = 0; count < size; count++) {
        result = sceDread(fd, out);
        if (result < 0)
            return result;
        out++;
        if (result == 0)
            break;
    }
    return count;
}
