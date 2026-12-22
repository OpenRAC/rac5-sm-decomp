/* RAC5 role
 * Symbol: func_1517E0
 * Name: SpawnCellsInRange
 * Kind: descriptive
 * Subsystem: Streaming / Object grid
 * Confidence: high
 * Behavior: Computes the grid cell range within 35 units of a position and
 *   returns 0 when it equals the stored range D_00393874. Otherwise it visits
 *   every cell of the new range that lies outside the active range, turns each
 *   packed entry of that cell back into a world position and creates its
 *   object with func_154620, or with func_1547C0 when no support is found
 *   below an active one. The entries go back to the free list and the cell is
 *   emptied. At the end it stores the new range and returns 1.
 * Evidence: func_151390 converts a position and radius to cell bounds, and
 *   LEVEL_01:0x151470 packs objects into the same 6-byte cells of D_00391B98
 *   with the same scale fields. func_01CB70 searches for the support under an
 *   active entry. The kinds of objects are not named by this body.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1517E0; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1517E0 */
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

extern Grid D_00391B98;
extern Regions D_00391B38;
extern Box D_00393874;

extern void func_151390(Box *out, float *position, float radius);
extern unsigned short *func_151368(int x, int z);
extern void *func_01CB70(float height, Vec4 *position, int first, int second, int mask, int hook);
extern void func_154620(int kind, Vec4 *position, void *support);
extern void func_1547C0(int kind, Vec4 *position);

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
    float x = D_00391B98.origin.x + (float)cellX * 16.0f;
    float y = D_00391B98.origin.y;
    float z = D_00391B98.origin.z + (float)cellZ * 16.0f;

    out->x = x + (float)cell->x * D_00391B98.scale.x;
    out->y = y + (float)cell->y * D_00391B98.scale.y;
    out->z = z + (float)cell->z * D_00391B98.scale.z;
}

static inline void SpawnSupported(int kind, Vec4 *position)
{
    void *support = func_01CB70(0.4f, position, D_00391B38.first | 1, D_00391B38.second | 1, 0xFFFF, 0);

    if (support != 0)
        func_154620(kind, position, support);
    else
        func_1547C0(kind, position);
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
        func_154620(kind, &position, 0);
}

static inline void SpawnCells(int x, int z)
{
    unsigned short *first = func_151368(x, z);
    int index = *first;
    int end = 0xFFF;
    Cell *cell;

    if (index == end)
        return;
    for (;;) {
        cell = &D_00391B98.cells[index];
        SpawnCell(cell, x, z);
        index = cell->next;
        if (index == end) {
            cell->next = D_00391B98.freeCell;
            break;
        }
    }
    D_00391B98.freeCell = *first;
    *first = 0xFFF;
}

int func_1517E0(float *center)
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

    func_151390(&box, center, 35.0f);
    if (SameBox(&box, &D_00393874))
        return 0;
    z0 = box.z0;
    x0 = box.x0;
    x1 = box.x1;
    z1 = box.z1;
    minX = D_00391B98.box.x0;
    minZ = D_00391B98.box.z0;
    maxX = D_00391B98.box.x1;
    maxZ = D_00391B98.box.z1;
    for (z = z0; z <= z1; z++) {
        inRow = z >= minZ && z <= maxZ;
        for (x = x0; x <= x1; x++) {
            if (inRow && x >= minX && x <= maxX)
                continue;
            SpawnCells(x, z);
        }
    }
    D_00393874 = box;
    return 1;
}
