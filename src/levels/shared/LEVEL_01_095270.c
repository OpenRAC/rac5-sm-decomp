/* RAC5 role
 * Symbol: func_095270
 * Name: AddBoxToGridCell
 * Kind: descriptive
 * Subsystem: Collision / Spatial grid
 * Confidence: high
 * Behavior: Adds an entry to a two-dimensional grid whose cells own ranges
 *   of an entry array. It measures the box from the grid origin and picks the
 *   cell under the middle of the box, doing nothing when the box is above the
 *   ceiling, below the origin or outside the grid. It packs the two corners
 *   into words of 10, 12 and 10 bits, stores the kind and the owner's handle,
 *   writes the entry index to the handle and raises the cell's count.
 * Evidence: The cell choice and the packing are the same as in the accepted
 *   grid insertion that uses linked lists, and the only callees are floorf and
 *   ceilf. The meaning of the kind value is unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x095270, LEVEL_02.REL + 0x09B940,
 *   LEVEL_03.REL + 0x094EA0 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x095270 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int w_00;
    unsigned short first;
    unsigned short count;
} Cell;

typedef struct {
    unsigned int low;
    unsigned int high;
    short kind;
    unsigned short *handle;
} Entry;

typedef struct {
    int width;
    int height;
    float origin[3];
    char pad14[0x24 - 0x14];
    float ceiling;
    char pad28[0x3C - 0x28];
    float cell_scale[2];
    float unit_scale[3];
    char pad50[0x60 - 0x50];
    Cell *cells;
    Entry *entries;
} Grid;

extern float floorf(float x);
extern float ceilf(float x);

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ int Max(int a, int b)
{
    return a > b ? a : b;
}

static __inline__ unsigned char Quantize(Grid *g, const Vec3 *lo, const Vec3 *hi, int *index, unsigned int *low, unsigned int *high)
{
    float lx = lo->x - g->origin[0];
    float ly = lo->y - g->origin[1];
    float lz = lo->z - g->origin[2];
    float hx = hi->x - g->origin[0];
    float hy = hi->y - g->origin[1];
    float hz = hi->z - g->origin[2];
    float ux, uy, uz;
    int width;
    int cx, cz, bx, bz, x0, y0, z0, x1, y1, z1;

    if (g->ceiling <= ly)
        return 0;
    if (hy <= 0.0f)
        return 0;
    cx = (int)floorf((lx + hx) * g->cell_scale[0]);
    cz = (int)floorf((lz + hz) * g->cell_scale[1]);
    width = g->width;
    if ((cx < 0) | (cx > width - 1) | (cz < 0) | (cz > g->height - 1))
        return 0;
    ux = g->unit_scale[0];
    uy = g->unit_scale[1];
    uz = g->unit_scale[2];
    bx = cx * 512 - 256;
    bz = cz * 512 - 256;

    x0 = Max((int)floorf(lx * ux) - bx, 0);
    y0 = Max((int)floorf(ly * uy), 0);
    z0 = Max((int)floorf(lz * uz) - bz, 0);
    x1 = Min((int)ceilf(hx * ux) - bx, 0x3FF);
    y1 = Min((int)ceilf(hy * uy), 0xFFF);
    z1 = Min((int)ceilf(hz * uz) - bz, 0x3FF);

    *low = x0 | (y0 << 20) | (z0 << 10);
    *high = x1 | (y1 << 20) | (z1 << 10);
    *index = cz * width + cx;
    return 1;
}

void func_095270(Grid *g, unsigned short *handle, const Vec3 *lo, const Vec3 *hi, unsigned int kind)
{
    int index;
    unsigned int low;
    unsigned int high;

    if (Quantize(g, lo, hi, &index, &low, &high)) {
        Cell *cell = &g->cells[index];
        int slot = cell->first + cell->count;
        Entry *entry;

        *handle = slot;
        entry = &g->entries[slot];
        entry->low = low;
        entry->high = high;
        entry->kind = kind;
        entry->handle = handle;
        cell->count++;
    }
}
