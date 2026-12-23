/* RAC5 role
 * Symbol: func_01EC1DC0
 * Name: FindDiscDirectory
 * Kind: descriptive
 * Subsystem: File I/O / Disc file system
 * Confidence: high
 * Behavior: Finds the directory of a path in the path table of the disc,
 *   component by component, and reads the first sector of that directory.
 *   Stores its position and size and returns 1, or returns -1 when a component
 *   is missing. Only the first four sectors of the path table are searched.
 * Evidence: cdvdfsBuildFS calls it with the position and size of the path
 *   table from the volume descriptor. The body reads sectors with
 *   func_01EC1998. The caller only tests for 0, so it does not notice the -1.
 * Scope: SCUS_976.15, BOOT 0x01EC1DC0, one placement
 */

/* USA boot 0x01EC1DC0, 632 bytes. */
typedef struct {
    unsigned int value;
} __attribute__((packed)) PackedWord;

typedef struct {
    unsigned char name_length;
    unsigned char attribute_length;
    PackedWord sector;
    char parent;
    char parent_high;
    char name[1];
} __attribute__((packed)) PathTableRecord;

typedef struct {
    unsigned char length;
    unsigned char attribute_length;
    PackedWord sector;
    PackedWord sector_big_endian;
    PackedWord bytes;
} __attribute__((packed)) DirectoryRecord;

extern unsigned char D_01FDBC40[];   /* four sectors */
extern int strncmp(const char *a, const char *b, unsigned int n);
extern char *strncpy(char *, const char *, unsigned int);
extern int func_01EC1998(int sector, int count, void *buffer);

int func_01EC1DC0(const char *path, unsigned int first_sector, unsigned int path_bytes,
                  unsigned int *sector, unsigned int *directory_bytes)
{
    char name[16];
    PathTableRecord *record;
    unsigned int offset;
    unsigned int size;
    unsigned int sectors;
    short index;
    int parent;
    int length;

    length = 0;
    path++;
    name[0] = '\0';
    parent = 1;
    index = 1;
    while (path[length] != '/' && path[length] != '\0')
        length++;
    strncpy(name, path, length);
    path += length;
    name[length] = '\0';

    sectors = path_bytes / 2048;
    if ((path_bytes % 2048 != 0 ? sectors + 1 : sectors) > 8192) {
        while (func_01EC1998(first_sector, 4, D_01FDBC40) != 0)
            ;
    } else {
        while (func_01EC1998(first_sector, sectors + (path_bytes % 2048 != 0), D_01FDBC40) != 0)
            ;
    }

    offset = 0;
    while (offset < path_bytes && offset < 8192) {
        record = (PathTableRecord *)(D_01FDBC40 + offset);
        if (strncmp(name, record->name, record->name_length) == 0 && record->parent == parent) {
            if (*path == '\0') {
                *(PackedWord *)sector = record->sector;
                while (func_01EC1998(*sector, 1, D_01FDBC40) != 0)
                    ;
                *(PackedWord *)directory_bytes = ((DirectoryRecord *)D_01FDBC40)->bytes;
                return 1;
            }
            name[0] = '\0';
            path++;
            parent = index;
            length = 0;
            while (path[length] != '/' && path[length] != '\0')
                length++;
            strncpy(name, path, length);
            path += length;
            name[length] = '\0';
        }
        index++;
        size = record->name_length + 8;
        size += record->name_length & 1;
        offset += size;
    }
    return -1;
}
