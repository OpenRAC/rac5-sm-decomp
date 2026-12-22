/* RAC5 role
 * Symbol: func_158058
 * Name: SpawnCellsInRange
 * Kind: descriptive
 * Subsystem: Streaming / Object grid
 * Confidence: high
 * Behavior: Computes the grid cell range within 35 units of a position and
 *   returns 0 when it equals the stored range D_003AAD94. Otherwise it visits
 *   every cell of the new range that lies outside the active range, turns each
 *   packed entry of that cell back into a world position and creates its
 *   object with func_15AE98, or with func_15B038 when no support is found
 *   below an active one. The entries go back to the free list and the cell is
 *   emptied. At the end it stores the new range and returns 1.
 * Evidence: func_157C08 converts a position and radius to cell bounds, and
 *   LEVEL_01:0x151470 packs objects into the same 6-byte cells of D_003A90B8
 *   with the same scale fields. func_01D4D0 searches for the support under an
 *   active entry. The kinds of objects are not named by this body.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x158058; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x158058 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char x;
    unsigned char z;
    unsigned short y;
    unsigned short active : 1;
    unsigned short kind : 3;
    unsigned short next : 12;
} Cell;

typedef struct {
    int x0, z0, x1, z1;
} Box;

typedef struct {
    char pad0000[0x49C];
    Cell cells[1024];
    int freeCell;
    char pad1CA0[0xC];
    Vec4 origin;
    char pad1CBC[0x14];
    Vec3 scale;
    Box box;
} Grid;

typedef struct {
    char pad00[0x40];
    unsigned int first;
    unsigned int second;
} Regions;

extern Grid D_003A90B8;
extern Regions D_003A9058;
extern Box D_003AAD94;

extern void func_157C08(Box *out, float *position, float radius);
extern unsigned short *func_157BE0(int x, int z);
extern void *func_01D4D0(float height, Vec4 *position, int first, int second, int mask, int hook);
extern void func_15AE98(int kind, Vec4 *position, void *support);
extern void func_15B038(int kind, Vec4 *position);

static inline int IsTrue(unsigned char value)
{
    return value;
}

static inline int SameBox(const Box *a, const Box *b)
{
    return IsTrue(a->x0 == b->x0 && a->z0 == b->z0 && a->x1 == b->x1 && a->z1 == b->z1);
}

static inline void GetCellPosition(Vec4 *out, Cell *cell, int cellX, int cellZ)
{
    float x = D_003A90B8.origin.x + (float)cellX * 16.0f;
    float y = D_003A90B8.origin.y;
    float z = D_003A90B8.origin.z + (float)cellZ * 16.0f;

    out->x = x + (float)cell->x * D_003A90B8.scale.x;
    out->y = y + (float)cell->y * D_003A90B8.scale.y;
    out->z = z + (float)cell->z * D_003A90B8.scale.z;
}

static inline void SpawnSupported(int kind, Vec4 *position)
{
    void *support = func_01D4D0(0.4f, position, D_003A9058.first | 1, D_003A9058.second | 1, 0xFFFF, 0);

    if (support != 0)
        func_15AE98(kind, position, support);
    else
        func_15B038(kind, position);
}

static inline void SpawnCell(Cell *cell, int x, int z)
{
    Vec4 position;
    int kind;

    GetCellPosition(&position, cell, x, z);
    kind = cell->kind;
    if (cell->active)
        SpawnSupported(kind, &position);
    else
        func_15AE98(kind, &position, 0);
}

static inline void SpawnCells(int x, int z)
{
    unsigned short *first = func_157BE0(x, z);
    int index = *first;
    int end = 0xFFF;
    Cell *cell;

    if (index == end)
        return;
    for (;;) {
        cell = &D_003A90B8.cells[index];
        SpawnCell(cell, x, z);
        index = cell->next;
        if (index == end) {
            cell->next = D_003A90B8.freeCell;
            break;
        }
    }
    D_003A90B8.freeCell = *first;
    *first = 0xFFF;
}

int func_158058(float *center)
{
    Box box;
    int x;
    int z;
    int x0;
    int z0;
    int x1;
    int z1;
    int minX;
    int minZ;
    int maxX;
    int maxZ;
    int inRow;

    func_157C08(&box, center, 35.0f);
    if (SameBox(&box, &D_003AAD94))
        return 0;
    z0 = box.z0;
    x0 = box.x0;
    x1 = box.x1;
    z1 = box.z1;
    minX = D_003A90B8.box.x0;
    minZ = D_003A90B8.box.z0;
    maxX = D_003A90B8.box.x1;
    maxZ = D_003A90B8.box.z1;
    for (z = z0; z <= z1; z++) {
        inRow = z >= minZ && z <= maxZ;
        for (x = x0; x <= x1; x++) {
            if (inRow && x >= minX && x <= maxX)
                continue;
            SpawnCells(x, z);
        }
    }
    D_003AAD94 = box;
    return 1;
}
