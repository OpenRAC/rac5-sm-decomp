/* RAC5 role
 * Symbol: func_01EC1AA0
 * Name: AddDirectoryContents
 * Kind: descriptive
 * Subsystem: File I/O / Disc file system
 * Confidence: high
 * Behavior: Enters the contents of one disc directory in the directory table
 *   and then does the same for each directory among them. It reads four
 *   sectors at a time, skips the first two records, stores name, position,
 *   size, parent and directory flag of each further record, and links the new
 *   entries as first child and next sibling. Returns 0, -1 when the table is
 *   full, or the result of a recursive step that is not 0.
 * Evidence: cdvdfsBuildFS calls it with the root entry. func_01EC1998 reads
 *   the sectors and func_01EC1A20 cuts the version suffix of a name. The
 *   offsets 0, 2, 10, 25, 32 and 33 are length, position, size, flags, name
 *   length and name of an ISO 9660 directory record. The field names are
 *   inferred.
 * Scope: SCUS_976.15, BOOT 0x01EC1AA0, one placement
 */

/* USA BOOT 0x01EC1AA0, 800 bytes; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options default.
 * Compiled 800 bytes; 1 differing word, at +0xD0. No matching credit.
 * Remaining difference: the constant -1 of the two link fields: retail loads it with addiu
 * $fp, $zero, -1 and this source with ori $fp, $zero, 0xFFFF, because the two fields are
 * unsigned short here. With signed fields, as cdvdfsBuildFS declares them, the loop pass
 * joins this constant with the -1 that the division of the offset by 2048 tests; the
 * function is then 8 bytes shorter and 148 words differ.
 * Reopen with a form in which the stored -1 is signed and stays apart from the -1 of that
 * division.
 */
typedef struct {
    char name[16];
    unsigned int sector;
    unsigned int bytes;
    short parent;
    unsigned short first_child;
    unsigned short next_sibling;
    short is_directory;
} DiscEntry;

typedef struct {
    unsigned int value;
} __attribute__((packed)) PackedWord;

typedef struct {
    unsigned char length;
    unsigned char attribute_length;
    PackedWord sector;
    PackedWord sector_big_endian;
    PackedWord bytes;
    PackedWord bytes_big_endian;
    unsigned char date[7];
    unsigned char flags;
    unsigned char unit_size;
    unsigned char gap_size;
    unsigned char volume[4];
    unsigned char name_length;
    char name[1];
} __attribute__((packed)) DirectoryRecord;

extern struct {
    DiscEntry *entries;
} cdvdfs_fs;
extern int cdvdfs_field_c00;   /* used entries */
extern int cdvdfs_field_c04;   /* table capacity */
extern unsigned char D_01FDBC40[];   /* four sectors */
extern char *strncpy(char *, const char *, unsigned int);
extern int func_01EC1998(int sector, int count, void *buffer);
extern void func_01EC1A20(char *name);

int func_01EC1AA0(short directory)
{
    unsigned int value;
    DirectoryRecord *record;
    int sector_count;
    int sector;
    int count;
    int limit;
    int offset;
    int seen;
    int flag;
    int result;
    short current;
    short entry;
    char *name;

    seen = 0;
    current = directory;
    sector_count = cdvdfs_fs.entries[directory].bytes / 2048 +
                   (cdvdfs_fs.entries[directory].bytes % 2048 != 0);
    for (sector = 0; sector < sector_count; sector += 4) {
        if (sector_count - sector < 4)
            count = sector_count - sector;
        else
            count = 4;
        while (func_01EC1998(cdvdfs_fs.entries[directory].sector + sector, count, D_01FDBC40) != 0)
            ;
        limit = count * 2048;
        for (offset = 0; offset < limit; offset += record->length) {
            record = (DirectoryRecord *)(D_01FDBC40 + offset);
            if (record->length == 0) {
                offset = offset / 2048 * 2048 + 2048;
            } else {
                if (seen >= 2) {
                    if (cdvdfs_field_c00 >= cdvdfs_field_c04)
                        return -1;
                    entry = cdvdfs_field_c00;
                    cdvdfs_field_c00++;
                    name = record->name;
                    *(PackedWord *)&value = record->bytes;
                    cdvdfs_fs.entries[entry].bytes = value;
                    *(PackedWord *)&value = record->sector;
                    cdvdfs_fs.entries[entry].sector = value;
                    cdvdfs_fs.entries[entry].parent = directory;
                    cdvdfs_fs.entries[entry].first_child = -1;
                    cdvdfs_fs.entries[entry].next_sibling = -1;
                    flag = record->flags & 2;
                    cdvdfs_fs.entries[entry].is_directory = flag != 0;
                    func_01EC1A20(name);
                    strncpy(cdvdfs_fs.entries[entry].name, name, record->name_length);
                    cdvdfs_fs.entries[entry].name[record->name_length] = '\0';
                    if ((short)cdvdfs_fs.entries[directory].first_child == -1)
                        cdvdfs_fs.entries[directory].first_child = entry;
                    else
                        cdvdfs_fs.entries[current].next_sibling = entry;
                    cdvdfs_fs.entries[entry].next_sibling = -1;
                    cdvdfs_fs.entries[entry].first_child = -1;
                    current = entry;
                }
                seen++;
            }
        }
    }

    current = cdvdfs_fs.entries[directory].first_child;
    while (current != -1) {
        if (cdvdfs_fs.entries[current].is_directory) {
            result = func_01EC1AA0(current);
            if (result != 0)
                return result;
        }
        current = cdvdfs_fs.entries[current].next_sibling;
    }
    return 0;
}
