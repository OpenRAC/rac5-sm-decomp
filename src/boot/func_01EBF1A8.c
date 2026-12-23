/* RAC5 role
 * Symbol: func_01EBF1A8
 * Name: GetDiscFileStatus
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Looks up a path in the cached disc table and fills a 64-byte
 *   status record with the mode of a directory or a read-only file and the
 *   file size. Returns 0, or -2 when the path does not exist.
 * Evidence: cdvddrvRegisterDevice stores this address in the status query
 *   slot of the disc driver. The body calls func_01EBEC30 and
 *   cdvdfsGetEntryFromPath. The name in the disc table and the directory mark
 *   follow the record that cdvdfsBuildFS fills.
 * Scope: SCUS_976.15, BOOT 0x01EBF1A8, one placement
 */

/* USA boot 0x01EBF1A8, 144 bytes. */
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
    unsigned int mode;
    unsigned int attributes;
    unsigned int size;
    unsigned char times[24];
    unsigned int size_high;
    unsigned int private_words[6];
} FileStatus;

extern char *strcpy(char *, const char *);
extern void *memset(void *, int, unsigned int);
extern void func_01EBEC30(char *path);
extern DiscEntry *cdvdfsGetEntryFromPath(const char *path);

int func_01EBF1A8(const char *path, void *stat)
{
    char disc_path[1024];
    FileStatus *status = stat;
    DiscEntry *entry;

    strcpy(disc_path, path);
    func_01EBEC30(disc_path + 7);
    entry = cdvdfsGetEntryFromPath(disc_path);
    if (entry == 0)
        return -2;
    memset(status, 0, sizeof(*status));
    if (entry->is_directory == 1) {
        status->mode = 0x11FF;
    } else {
        status->mode = 0x216D;
        status->size = entry->bytes;
    }
    return 0;
}
