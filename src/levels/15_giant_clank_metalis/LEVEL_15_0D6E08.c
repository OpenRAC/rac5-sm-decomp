/* RAC5 role
 * Symbol: func_0D6E08
 * Name: Grid_FindNearestBelow
 * Kind: descriptive
 * Subsystem: Collision / Surface grid
 * Confidence: medium
 * Behavior: Looks for the nearest record under a point in the level's
 *   three-dimensional grid D_0015B728. A point outside the grid's sides, below
 *   its floor or beyond its depth gives -1. Otherwise it starts in the point's
 *   cell, tests every record listed there with func_0D6A18 and keeps the
 *   smallest distance, then steps down one row at a time until the lowest row
 *   is done or the best distance is not larger than the depth already covered.
 *   When a record was found and the second argument is not null, the distance
 *   is stored there. Returns the record's index, or -1.
 * Evidence: func_0D6A18 is the accepted test of one 0x4C-byte record against
 *   a point that returns a distance. The cell index uses three sizes and
 *   per-axis cell dimensions, and the records are reached through per-cell
 *   lists of 16-bit indices. The starting limit comes from D_0016BE70; what
 *   the records describe is inferred to be surfaces or volumes.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0D6E08, LEVEL_21.REL + 0x0D6E08; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0D6E08 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char data[0x4C];
} Record;

typedef struct {
    char pad_00[0xC];
    Record *records;
    unsigned short *counts;
    unsigned short **lists;
    char pad_18[4];
    int sizeX;
    int sizeY;
    int sizeZ;
    Vec3 cell;
    Vec3 low;
    Vec3 high;
} Grid;

typedef struct {
    int value;
} Index;

extern Grid *D_0015B728;
extern float D_0016BE70;
extern int func_0D6A18(Record *record, const Vec3 *point, float *distance);

static __inline__ const Index *MinIndex(const Index *a, const Index *b)
{
    if (a->value < b->value) {
        return a;
    }
    return b;
}

static __inline__ int CellIndex(const Grid *grid, int x, int y, int z)
{
    return grid->sizeX * grid->sizeY * z + grid->sizeX * y + x;
}

static __inline__ float CellFloor(const Grid *grid, int y)
{
    return grid->low.y + grid->cell.y * (float)y;
}
static __inline__ float Depth(const Grid *grid, float py, int y)
{
    float bottom = grid->low.y + grid->cell.y * (float)y;
    return py - bottom;
}

int func_0D6E08(const Vec3 *point, float *distance)
{
    Index cellX;
    Index lastX;
    Index cellY;
    Index lastY;
    Index cellZ;
    Index lastZ;
    float found;
    Grid *grid;
    int x;
    int y;
    int z;
    int index;
    int best;
    float nearest;
    float depth;
    float px;
    float py;
    float pz;
    unsigned short *item;
    unsigned short *end;

    grid = D_0015B728;
    px = point->x;
    if (px < grid->low.x || grid->high.x < px) {
        return -1;
    }
    py = point->y;
    if (py < grid->low.y) {
        return -1;
    }
    pz = point->z;
    if (pz < grid->low.z || grid->high.z < pz) {
        return -1;
    }
    nearest = D_0016BE70;
    best = -1;
    cellX.value = (int)((px - grid->low.x) / grid->cell.x);
    lastX.value = grid->sizeX - 1;
    x = MinIndex(&cellX, &lastX)->value;
    cellY.value = (int)((py - grid->low.y) / grid->cell.y);
    lastY.value = grid->sizeY - 1;
    y = MinIndex(&cellY, &lastY)->value;
    cellZ.value = (int)((pz - grid->low.z) / grid->cell.z);
    lastZ.value = grid->sizeZ - 1;
    z = MinIndex(&cellZ, &lastZ)->value;
    depth = py - (grid->low.y + grid->cell.y * (float)y);
    for (;;) {
        index = CellIndex(D_0015B728, x, y, z);
        item = D_0015B728->lists[index];
        end = item + D_0015B728->counts[index];
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 7 of 178 words differ */
            for (; item < end; item++) {
                if (func_0D6A18(&D_0015B728->records[*item], point, &found) && found < nearest) {
                    best = *item;
                    nearest = found;
                }
            }
            if (y == 0 || nearest <= depth)
                goto done;
            y--;
            depth += D_0015B728->cell.y;
        } while (0);
    }
done:
    if (best >= 0 && distance != 0) {
        *distance = nearest;
    }
    return best;
}
