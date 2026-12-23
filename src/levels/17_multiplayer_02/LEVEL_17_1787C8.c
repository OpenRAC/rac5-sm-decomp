/* RAC5 role
 * Symbol: func_1787C8
 * Name: UpdateVisibleMeshLists
 * Kind: descriptive
 * Subsystem: Rendering / Static mesh grid
 * Confidence: high
 * Behavior: Finds the grid cell of the camera of both views. When one of
 *   them has entered a cell that neither camera was in before, it empties
 *   every mesh list and fills it again: for each new cell it walks the member
 *   indices of the cell and adds a record for every visible mesh that has none
 *   yet, with the flags, the mesh index and the transformed centre. The two
 *   cells are then remembered.
 * Evidence: func_000BF0 selects a view, func_000DC0 returns its camera and
 *   func_103B00 transforms a point by a matrix. The cell table holds start
 *   offsets into a byte array of mesh indices. The meaning of the status and
 *   mode bits of a mesh is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1787C8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1787C8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Camera;

typedef struct {
    unsigned int flags : 24;
    unsigned int index : 8;
    Vec3 position;
} Record;

typedef struct {
    char pad_00[0x44];
    unsigned char list;
    char pad_45[7];
    Record *record;
    char pad_50[0x14];
    unsigned int status;
    char pad_68[0x10];
    unsigned char mode;
    char pad_79[7];
} Mesh;

typedef struct {
    char pad_00[4];
    Vec3 center;
    char pad_10[0xA0];
    Record *records;
    int count;
    char pad_B8[4];
} List;

typedef struct {
    char pad_00[0xC];
    Mesh *meshes;
    char pad_10[0x2C];
    unsigned char list_count;
} Config;

typedef struct {
    char pad_00[4];
    Config *config;
    List *lists;
    char pad_0C[4];
    unsigned short *starts;
    unsigned char *members;
    int columns;
    int rows;
    float origin_x;
    float origin_z;
    char pad_28[8];
    float scale_x;
    float scale_z;
    int last_cells[2];
    char pad_40[8];
    unsigned int flags;
} Grid;

extern void *memset(void *p, int c, unsigned int n);
extern unsigned int func_000C10(void);
extern void func_000BF0(unsigned int view);
extern Camera *func_000DC0(void);
extern void func_103B00(Vec3 *out, Mesh *mesh, Vec3 *center);

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ int Max(int a, int b)
{
    return a < b ? b : a;
}

static __inline__ int FindCell(Grid *grid, const Vec3 *position)
{
    int row = Max(Min((int)((position->z - grid->origin_z) * grid->scale_z), grid->rows - 1), 0);
    int column = Max(Min((int)((position->x - grid->origin_x) * grid->scale_x), grid->columns - 1), 0);

    return row * grid->columns + column;
}

static __inline__ Record *Append(List *list)
{
    int count = list->count;

    list->count = count + 1;
    return &list->records[count];
}

void func_1787C8(Grid *grid)
{
    int cells[2];
    unsigned char same[2];
    unsigned char *flag = same;
    unsigned int view;
    unsigned int i;
    unsigned int j;
    unsigned int checked;
    unsigned int filled;
    unsigned int saved;
    int changed;
    Mesh *meshes;
    List *list;
    List *last;
    unsigned int flags;

    memset(flag, 0, sizeof(same));
    view = func_000C10();
    for (i = 0; i < 2; i++) {
        func_000BF0(i);
        cells[i] = FindCell(grid, &func_000DC0()->position);
        for (j = 0; j < 2; j++) {
            if (grid->last_cells[j] == cells[i])
                same[i] = 1;
        }
    }
    func_000BF0(view);
    changed = 0;
    for (checked = 0; checked < 2; checked++) {
        if (!same[checked])
            changed = 1;
    }
    if (!changed)
        return;
    meshes = grid->config->meshes;
    list = grid->lists;
    last = list + grid->config->list_count;
    for (; list != last; list++) {
        Record *record = list->records;
        Record *end = record + list->count;

        for (; record != end; record++) {
            Mesh *mesh = &meshes[record->index];

            mesh->record = 0;
        }
        list->count = 0;
    }
    flags = grid->flags;
    for (filled = 0; filled < 2; filled++) {
        int add = same[filled] ^ 1;
        int other;

        for (other = filled - 1; other < filled; other++) {
            if (other >= 0 && cells[filled] == cells[other])
                add = 0;
        }
        if (add) {
            List *lists = grid->lists;
            unsigned short *start = grid->starts + cells[filled];
            unsigned char *member = grid->members + start[0];
            unsigned char *end = grid->members + start[1];

            for (; member != end; member++) {
                unsigned int index = *member;
                Mesh *mesh = &meshes[index];

                if (mesh->record == 0 && (((mesh->status & 0x2F) ^ 1) | (mesh->mode & 0x18)) == 0) {
                    List *target = &lists[mesh->list];
                    Record *record = Append(target);

                    record->flags = flags;
                    record->index = index;
                    func_103B00(&record->position, mesh, &target->center);
                    mesh->record = record;
                }
            }
        }
    }
    for (saved = 0; saved < 2; saved++)
        grid->last_cells[saved] = cells[saved];
}
