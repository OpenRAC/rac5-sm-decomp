/* RAC5 role
 * Symbol: func_01EBEFB8
 * Name: ReadDiscDirectory
 * Kind: descriptive
 * Subsystem: CD / Device operations
 * Confidence: high
 * Behavior: Reads up to the given number of entries of an open disc
 *   directory. The first two are a dot and a double dot, the others come from
 *   the cached disc table with mode, size and name. Returns the number read or
 *   -9 for a bad handle.
 * Evidence: cdvddrvRegisterDevice stores this address in the directory read
 *   slot of the disc driver. The body walks the handle in D_01FDAE50 with
 *   cdvdfsGetEntryFromIndex. Each entry takes 324 bytes, the status words and
 *   a name.
 * Scope: SCUS_976.15, BOOT 0x01EBEFB8, one placement
 */

/* USA boot 0x01EBEFB8, 404 bytes. */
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

typedef struct {
    unsigned int mode;
    unsigned int attributes;
    unsigned int size;
    unsigned int times[6];
    unsigned int size_high;
    unsigned int private_words[6];
    char name[260];
} DirectoryEntry;

extern CdFileSlot D_01FDAE50[8];
extern void *memset(void *, int, unsigned int);
extern char *strcpy(char *, const char *);
extern DiscEntry *cdvdfsGetEntryFromIndex(short index);

int func_01EBEFB8(int fd, void *entries, int count)
{
    DirectoryEntry *out = entries;
    int index;

    if ((unsigned int)fd >= 8 || D_01FDAE50[fd].in_use == 0)
        return -9;
    for (index = 0; index < count; index++) {
        if (D_01FDAE50[fd].position == 0) {
            strcpy(out[index].name, ".");
            out[index].mode = 0x11FF;
        } else if (D_01FDAE50[fd].position == 1) {
            strcpy(out[index].name, "..");
            out[index].mode = 0x11FF;
        } else {
            if (D_01FDAE50[fd].entry != 0) {
                memset(out + index, 0, sizeof(*out));
                strcpy(out[index].name, D_01FDAE50[fd].entry->name);
                if (D_01FDAE50[fd].entry->is_directory == 1) {
                    out[index].mode = 0x11FF;
                } else {
                    out[index].mode = 0x216D;
                    out[index].size = D_01FDAE50[fd].entry->bytes;
                }
                D_01FDAE50[fd].entry = cdvdfsGetEntryFromIndex(D_01FDAE50[fd].entry->next_sibling);
            } else {
                return index;
            }
        }
        D_01FDAE50[fd].position++;
    }
    return index;
}
