/* Queries the grid cells for both camera positions and rebuilds the mesh
   lists when either camera crosses a cell boundary. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Camera;

typedef struct Entry Entry;

typedef struct {
    unsigned int flags;
    Vec3 position;
} MeshRecord;

struct Entry {
    float matrix[16];
    char pad40[4];
    unsigned char list_index;
    char pad45[7];
    MeshRecord *mesh;
    char pad50[0x14];
    unsigned int status;
    char pad68[0x10];
    unsigned char mode;
    char pad79[7];
};

typedef struct {
    char pad00[4];
    Vec3 point;
    char pad10[0xA0];
    MeshRecord *records;
    int count;
    char padB8[4];
} MeshList;

typedef struct {
    char pad00[0xC];
    Entry *entries;
    char pad10[0x2C];
    unsigned char list_count;
} GridConfig;

typedef struct {
    char pad00[4];
    GridConfig *config;
    MeshList *lists;
    char pad0C[4];
    unsigned short *cell_offsets;
    unsigned char *cell_entries;
    int columns, rows;
    float origin_x, origin_z;
    char pad28[8];
    float scale_x, scale_z;
    int previous[2];
    char pad40[8];
    unsigned int mesh_flags;
} Grid;

extern void *clear_bytes(void *, int, unsigned int) __asm__("memset");
extern unsigned int func_000C10(void);
extern void func_000BF0(unsigned int);
extern Camera *func_000DC0(void);
extern void func_1044F0(Vec3 *, const float *, const Vec3 *);

static __inline__ int clamp_cell(int cell, int count)
{
    if (cell > count - 1)
        cell = count - 1;
    if (cell < 0)
        cell = 0;
    return cell;
}

void func_185180(Grid *grid)
{
    int cell[2];
    unsigned char unchanged[2];
    unsigned int i, j;
    unsigned int old_camera;
    int rebuild = 0;
    Entry *entries;
    MeshList *list;
    MeshList *last_list;
    unsigned int flags;

    clear_bytes(unchanged, 0, sizeof(unchanged));
    old_camera = func_000C10();
    for (i = 0; i < 2; i++) {
        Camera *camera;
        int x, z;

        func_000BF0(i);
        camera = func_000DC0();
        z = clamp_cell((int)((camera->position.z - grid->origin_z) * grid->scale_z),
                       grid->rows);
        x = clamp_cell((int)((camera->position.x - grid->origin_x) * grid->scale_x),
                       grid->columns);
        cell[i] = z * grid->columns + x;
        for (j = 0; j < 2; j++) {
            if (grid->previous[j] == cell[i])
                unchanged[i] = 1;
        }
    }
    func_000BF0(old_camera);

    for (i = 0; i < 2; i++) {
        if (!unchanged[i])
            rebuild = 1;
    }
    if (!rebuild)
        return;

    entries = grid->config->entries;
    last_list = grid->lists + grid->config->list_count;
    for (list = grid->lists; list != last_list; list++) {
        MeshRecord *record;
        for (record = list->records; record != list->records + list->count; record++)
            entries[record->flags >> 24].mesh = 0;
        list->count = 0;
    }

    flags = grid->mesh_flags;
    for (i = 0; i < 2; i++) {
        const unsigned char *begin, *end;
        int add = unchanged[i] ^ 1;

        for (j = 0; j < i; j++) {
            if (cell[i] == cell[j])
                add = 0;
        }
        if (!add)
            continue;

        begin = grid->cell_entries + grid->cell_offsets[cell[i]];
        end = grid->cell_entries + grid->cell_offsets[cell[i] + 1];
        for (; begin != end; begin++) {
            unsigned int index = *begin;
            Entry *entry = &entries[index];
            MeshRecord *record;

            if (entry->mesh || (entry->status & 0x2F) != 1 || (entry->mode & 0x18))
                continue;

            list = &grid->lists[entry->list_index];
            record = &list->records[list->count++];
            record->flags = (record->flags & 0xFF000000u) | (flags & 0x00FFFFFFu);
            ((unsigned char *)&record->flags)[3] = index;
            func_1044F0(&record->position, entry->matrix, &list->point);
            entry->mesh = record;
        }
    }

    for (i = 0; i < 2; i++)
        grid->previous[i] = cell[i];
}

/* USA LEVEL_16 links 916 of 908 bytes with pinned.
   225 differing words, first at +0x0.
   Review the sibling view counts and transform binding. Reproduce the two
   loop induction variables and the original temporary layout. */
