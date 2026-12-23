/* RAC5 role
 * Symbol: func_01EBF238
 * Name: OpenDiscFile
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Opens a file of the cached disc table: reserves a handle and
 *   stores the table entry, position 0 and the flags in it. Returns the
 *   handle, -2 when the path is missing or a directory, -17 when both bits of
 *   0xA00 are set in the flags, or -24 without a free handle.
 * Evidence: cdvddrvRegisterDevice stores this address in the open slot of
 *   the disc driver. The body calls cdvdfsGetEntryFromPath and func_01EBECA8
 *   and fills D_01FDAEB0. The mode is not used.
 * Scope: SCUS_976.15, BOOT 0x01EBF238, one placement
 */

/* USA boot 0x01EBF238, 160 bytes. */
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
extern char *strcpy(char *, const char *);
extern void func_01EBEC30(char *path);
extern DiscEntry *cdvdfsGetEntryFromPath(const char *path);
extern int func_01EBECA8(void);

int func_01EBF238(const char *path, int flags, int mode)
{
    char disc_path[1024];
    DiscEntry *entry;
    int fd;

    strcpy(disc_path, path);
    func_01EBEC30(disc_path + 7);
    entry = cdvdfsGetEntryFromPath(disc_path);
    if (entry == 0 || entry->is_directory == 1)
        return -2;
    if ((flags & 0xA00) == 0xA00)
        return -0x11;
    fd = func_01EBECA8();
    if (fd < 0)
        return fd;
    D_01FDAEB0[fd].entry = entry;
    D_01FDAEB0[fd].position = 0;
    D_01FDAEB0[fd].flags = flags;
    return fd;
}
