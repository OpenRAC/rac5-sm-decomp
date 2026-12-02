/* USA boot at 0x01EC1AA0. Isolated prodg2953/ps2eeas link emitted 736 bytes for a 800-byte
 * retail body. 197 word positions differ, starting at +0x0.
 * Compare the original packed-to-aligned local word copy and test the short index lifetimes
 * through the recursive return.
 */

/* Populate a CD filesystem directory and recurse into its child directories. */
typedef struct __attribute__((packed)) {
    unsigned int value;
} PackedWord;

extern unsigned char D_01FDBC40[];
extern int func_01EC1998(unsigned int sector, unsigned int count, void *buffer);
extern char *strncpy(char *, const char *, unsigned int);

typedef struct {
    char name[16];
    unsigned int sector;
    unsigned int bytes;
    short parent;
    short first_child;
    short next_sibling;
    short is_directory;
} DiscEntry;

extern DiscEntry *cdvdfs_fs;
extern int cdvdfs_field_c00;
extern int cdvdfs_field_c04;
extern void func_01EC1A20(char *name);

int func_01EC1AA0(short directory)
{
    short last = directory;
    int offset;
    int seen = 0;
    unsigned int bytes = cdvdfs_fs[directory].bytes;
    int sectors = (bytes >> 11) + ((bytes & 2047) != 0);
    short child;

    for (offset = 0; offset < sectors; offset += 4) {
        int count = sectors - offset < 4 ? sectors - offset : 4;
        int position = 0;
        while (func_01EC1998(cdvdfs_fs[directory].sector + offset, count, D_01FDBC40) != 0)
            ;
        while (position < count * 2048) {
            unsigned char *record = D_01FDBC40 + position;
            if (record[0] == 0) {
                position = (position / 2048 + 1) * 2048;
            } else {
                if (seen >= 2) {
                    short entry;
                    char *name = (char *)record + 33;
                    if (cdvdfs_field_c00 >= cdvdfs_field_c04)
                        return -1;
                    entry = (short)cdvdfs_field_c00++;
                    cdvdfs_fs[entry].bytes = ((PackedWord *)(record + 10))->value;
                    cdvdfs_fs[entry].sector = ((PackedWord *)(record + 2))->value;
                    cdvdfs_fs[entry].parent = directory;
                    cdvdfs_fs[entry].first_child = -1;
                    cdvdfs_fs[entry].next_sibling = -1;
                    cdvdfs_fs[entry].is_directory = (record[25] & 2) != 0;
                    func_01EC1A20(name);
                    strncpy(cdvdfs_fs[entry].name, name, record[32]);
                    cdvdfs_fs[entry].name[record[32]] = '\0';
                    if (cdvdfs_fs[directory].first_child == -1)
                        cdvdfs_fs[directory].first_child = entry;
                    else
                        cdvdfs_fs[last].next_sibling = entry;
                    last = entry;
                    cdvdfs_fs[entry].next_sibling = -1;
                    cdvdfs_fs[entry].first_child = -1;
                }
                seen++;
                position += record[0];
            }
        }
    }

    for (child = cdvdfs_fs[directory].first_child; child != -1;
         child = cdvdfs_fs[child].next_sibling) {
        if (cdvdfs_fs[child].is_directory) {
            int result = func_01EC1AA0(child);
            if (result != 0)
                return result;
        }
    }
    return 0;
}
