/* RAC5 role
 * Symbol: cdvdfsGetEntryFromPath
 * Name: cdvdfsGetEntryFromPath
 * Kind: recovered
 * Subsystem: File I/O / Disc file system
 * Confidence: high
 * Behavior: Looks up a path in the directory table of the disc file system.
 *   It skips the first seven characters of the path, then follows each
 *   component through the 32-byte entries, treating a single dot and a double
 *   dot as the same and the parent directory. Returns the entry, the root
 *   entry for an empty path, or 0 when the table is missing or a component
 *   does not exist.
 * Evidence: The boot symbol table names the function. It walks the table at
 *   cdvdfs_fs, which cdvdfsFreeFS releases, by parent, first child and next
 *   sibling index, and compares names with strcmp and the strings D_01F26310
 *   and D_01F26318. The seven skipped characters fit the prefix cdrom0: but no
 *   check of the prefix exists here.
 * Scope: SCUS_976.15, BOOT 0x01EC2268, one placement
 */

/* USA boot 0x01EC2268, 544 bytes. */
typedef struct {
    char name[24];
    short parent;
    short first_child;
    short next_sibling;
    unsigned short flags;
} CdvdfsEntry;

extern CdvdfsEntry *cdvdfs_fs;
extern const char D_01F26310[];
extern const char D_01F26318[];
extern int strcmp(const char *, const char *);

CdvdfsEntry *cdvdfsGetEntryFromPath(const char *path)
{
    char name[16];
    int index = 0;
    int found;
    char *out;

    path += 7;
    if (!cdvdfs_fs)
        return 0;
    if (!path[1])
        return cdvdfs_fs;
    while (*path) {
        path++;
        out = name;
        while (*path && *path != '/')
            *out++ = *path++;
        *out = 0;
        if (!*path) {
            if (strcmp(name, D_01F26310) == 0)
                return &cdvdfs_fs[index];
            if (strcmp(name, D_01F26318) == 0)
                return &cdvdfs_fs[cdvdfs_fs[index].parent];
            index = cdvdfs_fs[index].first_child;
            while (index != -1) {
                if (strcmp(cdvdfs_fs[index].name, name) == 0)
                    return &cdvdfs_fs[index];
                index = cdvdfs_fs[index].next_sibling;
            }
            return 0;
        }
        if (strcmp(name, D_01F26310) != 0) {
            if (strcmp(name, D_01F26318) == 0) {
                index = cdvdfs_fs[index].parent;
            } else {
                found = 0;
                index = cdvdfs_fs[index].first_child;
                while (index != -1) {
                    if (strcmp(cdvdfs_fs[index].name, name) == 0) {
                        found = 1;
                        break;
                    }
                    index = cdvdfs_fs[index].next_sibling;
                }
                if (found != 1)
                    return 0;
            }
        }
    }
    return 0;
}
