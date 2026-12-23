/* RAC5 role
 * Symbol: func_01EBF4D0
 * Name: SeekDiscFile
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Moves the position of an open disc file from the start, the
 *   current position or the end and returns the new position. Returns -9 for a
 *   bad handle and -22 for a position outside the file; an unknown origin
 *   leaves the position unchanged.
 * Evidence: cdvddrvRegisterDevice stores this address in the seek slot of
 *   the disc driver. The body works on the handles in D_01FDAEB0 and compares
 *   with the file size of the table entry.
 * Scope: SCUS_976.15, BOOT 0x01EBF4D0, one placement
 */

/* USA boot 0x01EBF4D0, 280 bytes. */
typedef struct {
    char name[16];
    unsigned int sector;
    unsigned int bytes;
    short parent;
    short first_child;
    short next_sibling;
    short is_directory;
} DiscEntry;

typedef struct {
    DiscEntry *entry;
    unsigned int position;
    int flags;
    unsigned short used;
    unsigned short unassigned_0e;
} DiscFile;

extern DiscFile D_01FDAEB0[8];

long func_01EBF4D0(int fd, long offset, int whence)
{
    if ((unsigned int)fd >= 8 || D_01FDAEB0[fd].used == 0)
        return -9;
    switch (whence) {
    case 0:
        if (offset > D_01FDAEB0[fd].entry->bytes || offset < 0)
            return -0x16;
        D_01FDAEB0[fd].position = offset;
        break;
    case 1:
        if (offset + D_01FDAEB0[fd].position > D_01FDAEB0[fd].entry->bytes ||
            offset + D_01FDAEB0[fd].position < 0)
            return -0x16;
        D_01FDAEB0[fd].position += offset;
        break;
    case 2:
        if (offset > 0 || offset + D_01FDAEB0[fd].entry->bytes < 0)
            return -0x16;
        D_01FDAEB0[fd].position = D_01FDAEB0[fd].entry->bytes + offset;
        break;
    }
    return D_01FDAEB0[fd].position;
}
