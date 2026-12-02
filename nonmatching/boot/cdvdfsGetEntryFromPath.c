/*
 * USA SCUS_976.15 boot cdvdfsGetEntryFromPath at 0x01EC2268.
 * 544-byte retail body, measured with prodg2953 -O2 -G0 and the pinned GNU
 * assembler.
 * Isolated SN link produced 544 bytes with 92 differing words, first at +0x4c.
 * Revisit the cursor bounds and the separate terminal-component return paths
 * while preserving signed entry indices.
 */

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
    const char *cursor = path + 7;
    int index = 0;

    if (!cdvdfs_fs)
        return 0;
    if (!cursor[1])
        return cdvdfs_fs;
    if (*cursor) {
        do {
            char *out = name;
            int child;

            ++cursor;
            while (*cursor && *cursor != '/')
                *out++ = *cursor++;
            *out = '\0';

            if (!*cursor) {
                if (strcmp(name, D_01F26310) == 0)
                    return &cdvdfs_fs[index];
                if (strcmp(name, D_01F26318) == 0)
                    return &cdvdfs_fs[cdvdfs_fs[index].parent];

                child = cdvdfs_fs[index].first_child;
                while (child != -1) {
                    if (strcmp(cdvdfs_fs[child].name, name) == 0)
                        return &cdvdfs_fs[child];
                    child = cdvdfs_fs[child].next_sibling;
                }
                return 0;
            }

            if (strcmp(name, D_01F26310) == 0)
                continue;
            if (strcmp(name, D_01F26318) == 0) {
                index = cdvdfs_fs[index].parent;
            } else {
                index = cdvdfs_fs[index].first_child;
                while (index != -1) {
                    if (strcmp(cdvdfs_fs[index].name, name) == 0)
                        break;
                    index = cdvdfs_fs[index].next_sibling;
                }
                if (index == -1)
                    return 0;
            }
        } while (*cursor);
    }

    return 0;
}
