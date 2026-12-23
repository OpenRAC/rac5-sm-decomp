/* RAC5 role
 * Symbol: func_2072A0
 * Name: UpdateVisibleCrates
 * Kind: descriptive
 * Subsystem: Objects / Crates
 * Confidence: high
 * Behavior: Keeps the draw lists of a crate set up to date with the camera.
 *   It finds the cell of the visibility grid that holds the camera and returns
 *   when it is still the cell of the last call. Otherwise it empties the part
 *   list of every crate group and unlinks the crates from their parts, then
 *   walks the crates listed for the new cell. For each crate that is active
 *   and in the right state it adds a part to its group with the color of the
 *   set, the crate number and the world position of the group offset. The new
 *   cell is stored in the set. Returns nothing.
 * Evidence: The set record is the one that the function at LEVEL_01:0x1CBA58
 *   prepares, which also fills the stored cell with -1. func_0011C8 returns
 *   the camera matrix of the view selected by func_001000, and func_137108
 *   transforms a point. The crate draw function at LEVEL_01:0x1CC810 calls
 *   this first and then draws the groups that have parts. The loops over views
 *   run once in this level.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x2072A0; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x2072A0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float axes[12];
    Vec3 position;
    float w;
} Matrix;

typedef struct {
    unsigned int color : 24;
    unsigned int crate : 8;
    Vec3 position;
} Part;

typedef struct {
    int w00;
    Vec3 offset;
    char pad10[0xA0];
    Part *parts;
    unsigned int part_count;
    char padB8[4];
} Group;

typedef struct {
    Matrix matrix;
    char pad40[4];
    unsigned char group;
    char pad45[7];
    Part *part;
    char pad50[0x14];
    unsigned int flags;
    char pad68[0x10];
    unsigned char state;
    char pad79[7];
} Crate;

typedef struct {
    char pad00[0xC];
    Crate *crates;
    char pad10[0x2C];
    unsigned char group_count;
} Info;

typedef struct {
    char pad00[4];
    Info *info;
    Group *groups;
    char pad0C[4];
    unsigned short *cell_starts;
    unsigned char *cell_crates;
    int width;
    int depth;
    float min_x;
    float min_z;
    char pad28[8];
    float scale_x;
    float scale_z;
    int last_cells[1];
    char pad3C[8];
    unsigned int color;
} CrateSet;

extern void func_001000(int view);
extern int func_001020(void);
extern Matrix *func_0011C8(void);
extern void func_137108(Vec3 *out, const Matrix *matrix, const Vec3 *point);

static inline int Min(int a, int b)
{
    return a < b ? a : b;
}

static inline int Max(int a, int b)
{
    return a > b ? a : b;
}

static inline int Clamp(int value, int low, int high)
{
    return Max(low, Min(value, high));
}

static inline int GetCell(const CrateSet *set, const Vec3 *position)
{
    int x = (int)((position->x - set->min_x) * set->scale_x);
    int z = (int)((position->z - set->min_z) * set->scale_z);

    return Clamp(z, 0, set->depth - 1) * set->width + Clamp(x, 0, set->width - 1);
}

static inline void ClearGroup(Group *group, Crate *crates)
{
    Part *part = group->parts;
    Part *end = part + group->part_count;

    for (; part != end; part++) {
        Crate *crate = &crates[part->crate];

        crate->part = 0;
    }
    group->part_count = 0;
}

static inline void AddPart(Group *groups, Crate *crate, unsigned int index, unsigned int color)
{
    Group *group = &groups[crate->group];
    Part *part = &group->parts[group->part_count];

    group->part_count++;
    part->color = color;
    part->crate = index;
    func_137108(&part->position, &crate->matrix, &group->offset);
    crate->part = part;
}

void func_2072A0(CrateSet *set)
{
    int cells[1];
    unsigned int color;
    unsigned char same[1] = { 0 };
    int *last = set->last_cells;
    int view = func_001020();
    int changed;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int m;
    unsigned int n;

    for (i = 0; i < 1; i++) {
        func_001000(i);
        cells[i] = GetCell(set, &func_0011C8()->position);
        for (j = 0; j < 1; j++) {
            if (last[j] == cells[i])
                same[i] = 1;
        }
    }
    func_001000(view);
    changed = 0;
    for (k = 0; k < 1; k++) {
        if (!same[k])
            changed = 1;
    }
    if (changed) {
        Crate *crates = set->info->crates;
        Group *group = set->groups;
        Group *end = group + set->info->group_count;

        for (; group != end; group++)
            ClearGroup(group, crates);
        color = set->color;
        for (m = 0; m < 1; m++) {
            int fresh = same[m] ^ 1;
            int other;

            for (other = m - 1; other < m; other++) {
                if (other >= 0 && cells[m] == cells[other])
                    fresh = 0;
            }
            if (fresh) {
                unsigned short *start = &set->cell_starts[cells[m]];
                unsigned char *item = set->cell_crates + start[0];
                unsigned char *stop = set->cell_crates + start[1];
                Group *groups = set->groups;

                for (; item != stop; item++) {
                    unsigned int index = *item;
                    Crate *crate = &crates[index];

                    if ((((crate->flags & 0x2F) ^ 1) | (crate->state & 0x18)) == 0)
                        AddPart(groups, crate, index, color);
                }
            }
        }
        for (n = 0; n < 1; n++)
            last[n] = cells[n];
    }
}
