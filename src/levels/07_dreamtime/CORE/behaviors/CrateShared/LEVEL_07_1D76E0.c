/* RAC5 role
 * Symbol: func_1D76E0
 * Name: BuildItemGrid
 * Kind: descriptive
 * Subsystem: Level / Item grid
 * Confidence: medium
 * Behavior: Finds the horizontal bounds of the items whose first flag bit is
 *   set and divides them into cells about as large as the margin. It allocates
 *   one start index per cell and one more at the end, counting the items that
 *   lie within the margin of each cell. It then allocates the item list, fills
 *   it cell by cell with item indices, and stores the arrays, sizes, origin,
 *   cell sizes and their inverses in the grid.
 * Evidence: func_1127F0 is the memory allocation used by the whole level
 *   code, called here with the file name D_0023FC40 and lines 643 and 679. The
 *   items are 128-byte records with a position at 0x30. What the items are is
 *   not known; the only caller passes an array and a count from a level record
 *   together with a float from another record.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1D76E0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1D76E0 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Item {
    char pad00[0x30];
    Vec4 pos;
    char pad40[0x24];
    unsigned int flags;
    char pad68[0x18];
} Item;

typedef struct Grid {
    unsigned short *starts;
    unsigned char *list;
    int nx;
    int nz;
    float minX;
    float minZ;
    float cellX;
    float cellZ;
    float invX;
    float invZ;
} Grid;

extern char D_0023FC40[];

extern float ceilf(float x);
extern void *func_1127F0(int size, int type, char *file, int line);

static __inline__ float *Max(float *a, float *b)
{
    return *b < *a ? a : b;
}

static __inline__ float MaxValue(float a, float b)
{
    return *Max(&a, &b);
}

void func_1D76E0(Grid *grid, Item *items, int count, float margin)
{
    float minX;
    float minZ;
    float maxX;
    float maxZ;
    float sizeX;
    float sizeZ;
    float cellX;
    float cellZ;
    float inv;
    float x;
    float z;
    float edgeX;
    float edgeZ;
    float x0;
    float x1;
    float z0;
    float z1;
    Item *o;
    Item *end;
    Item *member;
    Item *lastMember;
    Item *entry;
    Item *lastEntry;
    unsigned short *starts;
    unsigned short *size;
    unsigned short *start;
    unsigned char *list;
    unsigned char *out;
    int nx;
    int nz;
    int i;
    int j;
    int n;
    int total;
    int col;

    minX = 1.0e30f;
    minZ = 1.0e30f;
    maxX = -1.0e30f;
    maxZ = -1.0e30f;
    n = 0;
    end = items + count;
    for (o = items; o != end; o++) {
        if (o->flags & 1) {
            x = o->pos.x;
            z = o->pos.z;
            if (x < minX)
                minX = x;
            if (z < minZ)
                minZ = z;
            if (x > maxX)
                maxX = x;
            if (z > maxZ)
                maxZ = z;
            n++;
        }
    }
    if (n != 0) {
        sizeX = MaxValue(maxX - minX, 1.0f);
        sizeZ = MaxValue(maxZ - minZ, 1.0f);
    } else {
        sizeX = sizeZ = 1.0f;
    }
    inv = 1.0f / margin;
    nx = (int)ceilf(sizeX * inv);
    nz = (int)ceilf(sizeZ * inv);
    cellX = sizeX * (1.0f / (float)nx);
    cellZ = sizeZ * (1.0f / (float)nz);
    starts = (unsigned short *)func_1127F0((nx * nz) * 2 | 1, 0, D_0023FC40, 0x283);
    size = starts;
    total = 0;
    for (j = 0; j != nz; j++) {
        edgeZ = minZ + (float)j * cellZ;
        z0 = edgeZ - margin;
        edgeZ = edgeZ + cellZ;
        z1 = edgeZ + margin;
        for (i = 0; i != nx; i++) {
            edgeX = minX + (float)i * cellX;
            x0 = edgeX - margin;
            edgeX = edgeX + cellX;
            x1 = edgeX + margin;
            n = 0;
            lastMember = items + count;
            for (member = items; member != lastMember; member++) {
                if (member->flags & 1) {
                    x = member->pos.x;
                    z = member->pos.z;
                    if (x >= x0 && x <= x1 && z >= z0 && z <= z1)
                        n++;
                }
            }
            *size++ = n;
            total += n;
        }
    }
    list = (unsigned char *)func_1127F0(total + 1, 0, D_0023FC40, 0x2A7);
    out = list;
    start = starts;
    for (j = 0; j != nz; j++) {
        edgeZ = minZ + (float)j * cellZ;
        z0 = edgeZ - margin;
        edgeZ = edgeZ + cellZ;
        z1 = edgeZ + margin;
        for (col = 0; col != nx; col++, start++) {
            edgeX = minX + (float)col * cellX;
            x0 = edgeX - margin;
            edgeX = edgeX + cellX;
            x1 = edgeX + margin;
            *start = out - list;
            entry = items;
            for (lastEntry = entry + count; entry != lastEntry; entry++) {
                if (entry->flags & 1) {
                    x = entry->pos.x;
                    z = entry->pos.z;
                    if (x >= x0 && x <= x1 && z >= z0 && z <= z1)
                        *out++ = entry - items;
                }
            }
        }
    }
    *start = out - list;
    grid->starts = starts;
    grid->list = list;
    grid->nx = nx;
    grid->nz = nz;
    grid->minX = minX;
    grid->minZ = minZ;
    grid->cellX = cellX;
    grid->cellZ = cellZ;
    grid->invX = 1.0f / cellX;
    grid->invZ = 1.0f / cellZ;
}
