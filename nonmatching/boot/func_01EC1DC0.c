/* USA boot at 0x01EC1DC0. Isolated prodg2953/ps2eeas link emitted 608 bytes for a 632-byte
 * retail body. 150 word positions differ, starting at +0x8.
 * Recover the original path-separator loops and the lifetime of the halfword record index.
 * Check the packed copy with the ProDG register saves.
 */

/* Search the disc path table and read the first sector of the selected directory. */
typedef struct __attribute__((packed)) {
    unsigned int value;
} PackedWord;

extern unsigned char D_01FDBC40[];
extern int func_01EC1998(unsigned int sector, unsigned int count, void *buffer);
extern char *strncpy(char *, const char *, unsigned int);

extern int strncmp(const char *, const char *, unsigned int);

static __inline__ int component_length(const char *path)
{
    int length = 0;
    while (path[length] != '/' && path[length] != '\0')
        length++;
    return length;
}

int func_01EC1DC0(const char *path, unsigned int first_sector, unsigned int path_bytes,
                   unsigned int *sector, PackedWord *directory_bytes)
{
    char name[16];
    int parent = 1;
    int index = 1;
    unsigned int position = 0;
    unsigned int sectors;
    int length;

    path++;
    name[0] = '\0';
    length = component_length(path);
    strncpy(name, path, length);
    path += length;
    name[length] = '\0';

    sectors = (path_bytes >> 11) + ((path_bytes & 2047) != 0);
    if (sectors > 8192) {
        while (func_01EC1998(first_sector, 4, D_01FDBC40) != 0)
            ;
    } else {
        while (func_01EC1998(first_sector, sectors, D_01FDBC40) != 0)
            ;
    }

    if (path_bytes != 0) {
        do {
            unsigned char *record = D_01FDBC40 + position;
            unsigned int entry_length;
            if (strncmp(name, (const char *)record + 8, record[0]) == 0 &&
                (signed char)record[6] == parent) {
                if (*path == '\0') {
                    PackedWord *sector_word = (PackedWord *)sector;
                    *sector_word = *(PackedWord *)(record + 2);
                    while (func_01EC1998(*sector, 1, D_01FDBC40) != 0)
                        ;
                    *directory_bytes = *(PackedWord *)(D_01FDBC40 + 10);
                    return 1;
                }
                name[0] = '\0';
                path++;
                parent = index;
                length = component_length(path);
                strncpy(name, path, length);
                path += length;
                name[length] = '\0';
            }
            index = (short)(index + 1);
            entry_length = record[0];
            position += 8 + entry_length + (entry_length & 1);
        } while (position < path_bytes && position < 8192);
    }
    return -1;
}
