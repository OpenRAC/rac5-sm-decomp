/* USA boot cdvdfsBuildFS (480 body bytes).
 * Isolated prodg2953 link gives 432 bytes and 98 differing words.
 * The first differing word starts at byte 0.
 * Confirm the packed descriptor copy and recover the per-field directory-base reloads.
 */
struct IsoNumber {
    unsigned int value;
} __attribute__((packed));

struct VolumeDescriptor {
    unsigned char fields00[0x84];
    struct IsoNumber path_table_size;
    unsigned char size_be[4];
    struct IsoNumber path_table_sector;
} __attribute__((packed));

struct CdvdDirectory {
    unsigned char name[16];
    unsigned int sector;
    unsigned int size;
    short index;
    short parent;
    short child;
    short used;
};

extern void *cdvdfs_fs;
extern int cdvdfs_field_c00;
extern int cdvdfs_field_c04;
extern struct VolumeDescriptor D_01FDBC40;
extern const unsigned char D_01F26308[];
extern void *malloc(unsigned int);
extern void free(void *);
extern int func_01EC1998(int, int, void *);
extern int func_01EC1DC0(const char *, unsigned int, unsigned int,
                         unsigned int *, unsigned int *);
extern int func_01EC1AA0(short);

int cdvdfsBuildFS(const char *path, int capacity)
{
    struct IsoNumber path_table_sector;
    struct IsoNumber path_table_size;
    unsigned int sector;
    unsigned int size;
    short root;
    int result;

    if (cdvdfs_fs)
        return -4;
    cdvdfs_fs = malloc(capacity * (unsigned int)sizeof(struct CdvdDirectory));
    if (!cdvdfs_fs)
        return -2;

    cdvdfs_field_c04 = capacity;
    cdvdfs_field_c00 = 0;
    while (func_01EC1998(16, 1, &D_01FDBC40))
        ;
    path_table_sector = D_01FDBC40.path_table_sector;
    path_table_size = D_01FDBC40.path_table_size;
    if (!func_01EC1DC0(path, path_table_sector.value, path_table_size.value,
                       &sector, &size)) {
        free(cdvdfs_fs);
        cdvdfs_fs = 0;
        return -3;
    }
    if (cdvdfs_field_c00 >= cdvdfs_field_c04) {
        free(cdvdfs_fs);
        cdvdfs_fs = 0;
        return -1;
    }

    root = cdvdfs_field_c00++;
    ((struct CdvdDirectory *)cdvdfs_fs)[root].size = size;
    ((struct CdvdDirectory *)cdvdfs_fs)[root].sector = sector;
    ((struct CdvdDirectory *)cdvdfs_fs)[root].index = root;
    ((struct CdvdDirectory *)cdvdfs_fs)[root].parent = -1;
    ((struct CdvdDirectory *)cdvdfs_fs)[root].child = -1;
    ((struct CdvdDirectory *)cdvdfs_fs)[root].used = 1;
    ((struct CdvdDirectory *)cdvdfs_fs)[root].name[0] = D_01F26308[0];
    result = func_01EC1AA0(root);
    if (result) {
        free(cdvdfs_fs);
        cdvdfs_fs = 0;
    }
    return result;
}
