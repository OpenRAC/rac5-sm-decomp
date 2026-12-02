/* Alternative for USA boot cdvdfsBuildFS.
 * Scalar packed-field reads give 111 differing words in a 420-byte link with the prodg2953 route, first at byte 0.
 */
typedef unsigned int UnalignedWord __attribute__((aligned(1)));

struct VolumeDescriptor {
    unsigned char fields00[0x84];
    UnalignedWord path_table_size;
    unsigned char size_be[4];
    UnalignedWord path_table_sector;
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
    if (!func_01EC1DC0(path, D_01FDBC40.path_table_sector, D_01FDBC40.path_table_size,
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
