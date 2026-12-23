/* RAC5 role
 * Symbol: cdvdfsBuildFS
 * Name: cdvdfsBuildFS
 * Kind: recovered
 * Subsystem: File I/O / Disc file system
 * Confidence: high
 * Behavior: Builds the directory table of the disc below a path. Allocates a
 *   table for the given number of entries, reads the volume descriptor at
 *   sector 16, finds the starting directory through the path table, enters it
 *   as the root and then adds its contents recursively. Returns 0, or -4 when
 *   a table exists, -2 without memory, -3 when the lookup returns 0, -1 when
 *   the table is full, or the error of the recursive step.
 * Evidence: The boot symbol table names this address and cdvdfs_fs, which
 *   cdvdfsFreeFS releases. func_01EC1998 reads sectors through sceCdRead; the
 *   word at 0x8C and the word at 0x84 of D_01FDBC40 are the path table
 *   position and size of an ISO 9660 descriptor. The entry field names are
 *   inferred from the values stored here.
 * Scope: SCUS_976.15, BOOT 0x01EC2038, one placement
 */

/* USA boot 0x01EC2038, 480 bytes. */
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
    unsigned int value;
} __attribute__((packed)) PackedWord;

typedef struct {
    unsigned char fields00[0x84];
    PackedWord path_table_bytes;
    PackedWord path_table_bytes_big_endian;
    PackedWord path_table_sector;
} __attribute__((packed)) VolumeDescriptor;

extern VolumeDescriptor D_01FDBC40;
extern struct {
    DiscEntry *entries;
} cdvdfs_fs;
extern int cdvdfs_field_c00;   /* used entries */
extern int cdvdfs_field_c04;   /* table capacity */
extern void *malloc(unsigned int);
extern void free(void *);
extern char *strcpy(char *, const char *);
extern int func_01EC1998(int sector, int count, void *buffer);
extern int func_01EC1DC0(const char *path, unsigned int first_sector, unsigned int path_bytes,
                         unsigned int *sector, unsigned int *directory_bytes);
extern int func_01EC1AA0(short directory);

int cdvdfsBuildFS(const char *path, int capacity)
{
    unsigned int first_sector;
    unsigned int path_bytes;
    unsigned int sector;
    unsigned int bytes;
    short root;
    int result;

    if (cdvdfs_fs.entries != 0)
        return -4;
    cdvdfs_fs.entries = malloc(capacity * sizeof(DiscEntry));
    if (cdvdfs_fs.entries == 0)
        return -2;
    cdvdfs_field_c04 = capacity;
    cdvdfs_field_c00 = 0;

    while (func_01EC1998(16, 1, &D_01FDBC40) != 0)
        ;
    *(PackedWord *)&first_sector = D_01FDBC40.path_table_sector;
    *(PackedWord *)&path_bytes = D_01FDBC40.path_table_bytes;
    if (func_01EC1DC0(path, first_sector, path_bytes, &sector, &bytes) == 0) {
        free(cdvdfs_fs.entries);
        cdvdfs_fs.entries = 0;
        return -3;
    }
    if (cdvdfs_field_c00 >= cdvdfs_field_c04) {
        free(cdvdfs_fs.entries);
        cdvdfs_fs.entries = 0;
        return -1;
    }

    root = cdvdfs_field_c00;
    cdvdfs_field_c00++;
    cdvdfs_fs.entries[root].bytes = bytes;
    cdvdfs_fs.entries[root].sector = sector;
    cdvdfs_fs.entries[root].parent = root;
    cdvdfs_fs.entries[root].first_child = -1;
    cdvdfs_fs.entries[root].next_sibling = -1;
    cdvdfs_fs.entries[root].is_directory = 1;
    strcpy(cdvdfs_fs.entries[root].name, "");
    result = func_01EC1AA0(root);
    if (result != 0) {
        free(cdvdfs_fs.entries);
        cdvdfs_fs.entries = 0;
        return result;
    }
    return 0;
}
