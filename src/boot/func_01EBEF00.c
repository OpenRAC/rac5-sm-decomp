/* RAC5 role
 * Symbol: func_01EBEF00
 * Name: OpenDiscDirectory
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Opens a directory of the cached disc table: reserves a directory
 *   handle and points it to the first entry. Returns the handle, or -2 when
 *   the path is missing or not a directory.
 * Evidence: cdvddrvRegisterDevice stores this address in the directory open
 *   slot of the disc driver. The body calls func_01EBED20,
 *   cdvdfsGetEntryFromPath and cdvdfsGetEntryFromIndex. A failed reservation
 *   is not tested: the index -24 is used as it is.
 * Scope: SCUS_976.15, BOOT 0x01EBEF00, one placement
 */

/* USA boot 0x01EBEF00, 180 bytes. */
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
    int position;
    unsigned short in_use;
    unsigned short unassigned_0a;
} CdFileSlot;

extern CdFileSlot D_01FDAE50[8];
extern char *strcpy(char *, const char *);
extern void func_01EBEC30(char *path);
extern int func_01EBED20(void);
extern int func_01EBED60(unsigned int index);
extern DiscEntry *cdvdfsGetEntryFromPath(const char *path);
extern DiscEntry *cdvdfsGetEntryFromIndex(short index);

int func_01EBEF00(const char *path)
{
    char disc_path[1024];
    int fd;

    strcpy(disc_path, path);
    func_01EBEC30(disc_path + 7);
    fd = func_01EBED20();
    D_01FDAE50[fd].entry = cdvdfsGetEntryFromPath(disc_path);
    if (D_01FDAE50[fd].entry != 0 && D_01FDAE50[fd].entry->is_directory == 1) {
        D_01FDAE50[fd].entry = cdvdfsGetEntryFromIndex(D_01FDAE50[fd].entry->first_child);
        D_01FDAE50[fd].position = 0;
        return fd;
    }
    func_01EBED60(fd);
    return -2;
}
