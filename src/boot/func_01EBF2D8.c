/* RAC5 role
 * Symbol: func_01EBF2D8
 * Name: ReadDiscFile
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Reads bytes from an open disc file at its current position and
 *   moves the position. The start inside a sector goes through a one-sector
 *   buffer that is kept between calls, the rest is read straight to the target
 *   in whole sectors. Returns the byte count, 0 at the end, -9 for a bad
 *   handle or -1051 for a read error.
 * Evidence: cdvddrvRegisterDevice stores this address in the read slot of
 *   the disc driver. The body calls func_01EBED98 and memcpy and keeps the
 *   sector number at the end of D_01FDAF40. The last sector is read whole, so
 *   up to 2047 bytes behind the requested range are overwritten.
 * Scope: SCUS_976.15, BOOT 0x01EBF2D8, one placement
 */

/* USA boot 0x01EBF2D8, 468 bytes. */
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

typedef struct {
    unsigned char data[2048];
    unsigned int sector;
} SectorBuffer;

extern DiscFile D_01FDAEB0[8];
extern SectorBuffer D_01FDAF40;
extern void *memcpy(void *, const void *, unsigned int);
extern int func_01EBED98(int lba, int sectors, void *buffer);

int func_01EBF2D8(int fd, void *dst, int size)
{
    unsigned int done = 0;
    unsigned int position;
    unsigned int sector;
    unsigned int offset;
    unsigned int bytes;
    DiscEntry *entry;

    if ((unsigned int)fd >= 8 || D_01FDAEB0[fd].used == 0)
        return -9;
    if ((D_01FDAEB0[fd].flags & 2) != 0 && (D_01FDAEB0[fd].flags & 1) == 0)
        return -9;
    entry = D_01FDAEB0[fd].entry;
    position = D_01FDAEB0[fd].position;
    if (size + position > entry->bytes)
        size = entry->bytes - position;
    if (size == 0)
        return 0;
    sector = entry->sector + position / 2048;
    offset = position % 2048;
    if (offset != 0) {
        if (sector != D_01FDAF40.sector) {
            if (func_01EBED98(sector, 1, D_01FDAF40.data) < 0)
                return -0x41B;
            D_01FDAF40.sector = sector;
        }
        bytes = 2048 - offset;
        memcpy(dst, D_01FDAF40.data + offset, bytes);
        if (bytes >= size) {
            D_01FDAEB0[fd].position += size;
            return size;
        }
        done = bytes;
        dst = (unsigned char *)dst + done;
        D_01FDAEB0[fd].position += done;
        sector++;
    }
    bytes = size - done;
    if (func_01EBED98(sector, bytes / 2048 + (bytes % 2048 != 0), dst) < 0)
        return -0x41B;
    D_01FDAEB0[fd].position += bytes;
    return size;
}
