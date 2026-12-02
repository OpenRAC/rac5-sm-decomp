/* USA LEVEL_01.REL, 0x095AA0. Collect references overlapping a query box
 * from each grid tile's array and linked list. */
typedef struct {
    float x, y, z;
} GridPoint;

typedef struct GridLink GridLink;

struct GridLink {
    GridLink *next;
    unsigned int lower;
    unsigned int upper;
    unsigned short flags;
};

typedef struct {
    unsigned int lower;
    unsigned int upper;
    unsigned short flags;
    void *reference;
} GridItem;

typedef struct {
    GridLink *head;
    unsigned short first;
    unsigned short count;
} GridTile;

typedef struct {
    int width;
    int depth;
    GridPoint origin;
    unsigned char reserved_14[0x44 - 0x14];
    GridPoint scale;
    unsigned char reserved_50[0x60 - 0x50];
    GridTile *tiles;
    GridItem *items;
} QueryGrid;

extern float floorf(float);
extern float ceilf(float);

static __inline__ int outside(unsigned int lower, unsigned int upper,
                              unsigned short flags, int xlo, int xhi,
                              int zlo, int zhi, unsigned int ylo,
                              unsigned int yhi, int mask, int value)
{
    return ((flags & mask) ^ value) |
           (xhi < (int)(lower & 0x3FF)) |
           (yhi < lower) |
           (zhi < (int)(lower & 0xFFC00)) |
           ((int)(upper & 0x3FF) < xlo) |
           (upper < ylo) |
           ((int)(upper & 0xFFC00) < zlo);
}

int func_095AA0(void **out, QueryGrid *grid, const GridPoint *lower,
                const GridPoint *upper, int mask, int value)
{
    int ylo = (int)floorf((lower->y - grid->origin.y) * grid->scale.y);
    int yhi;
    int xmin, xmax, zmin, zmax;
    int x0, x1, z0, z1;
    int xlo, xhi, zlo, zhi;
    unsigned int packed_ylo, packed_yhi;
    GridTile *row;
    void **cursor = out;
    int x, z;

    if (ylo >= 4096)
        return 0;
    yhi = (int)ceilf((upper->y - grid->origin.y) * grid->scale.y);
    if (yhi < 0)
        return 0;

    xmin = (int)floorf((lower->x - grid->origin.x) * grid->scale.x) + 256;
    zmin = (int)floorf((lower->z - grid->origin.z) * grid->scale.z) + 256;
    xmax = (int)ceilf((upper->x - grid->origin.x) * grid->scale.x) + 256;
    zmax = (int)ceilf((upper->z - grid->origin.z) * grid->scale.z) + 256;
    x0 = (xmin >> 9) - 1;
    z0 = (zmin >> 9) - 1;
    x1 = xmax >> 9;
    z1 = zmax >> 9;

    if ((grid->width - 1 < x0) | (grid->depth - 1 < z0) | (x1 < 0) | (z1 < 0))
        return 0;

    x0 = x0 > 0 ? x0 : 0;
    z0 = z0 > 0 ? z0 : 0;
    x1 = x1 < grid->width ? x1 : grid->width - 1;
    z1 = z1 < grid->depth ? z1 : grid->depth - 1;

    packed_ylo = (unsigned int)(ylo > 0 ? ylo : 0) << 20;
    packed_yhi = yhi < 4095 ? ((unsigned int)(yhi + 1) << 20) - 1 : ~0U;

    row = grid->tiles + z0 * grid->width + x0;
    zlo = (int)((unsigned int)(zmin - z0 * 512) << 10);
    zhi = (int)((unsigned int)(zmax - z0 * 512) << 10);
    for (z = z0; z <= z1; ++z) {
        xlo = xmin - x0 * 512;
        xhi = xmax - x0 * 512;
        for (x = x0; x <= x1; ++x) {
            GridTile *tile = row + (x - x0);
            GridItem *item = grid->items + tile->first;
            GridItem *end = item + tile->count;
            GridLink *entry;

            while (item != end) {
                int rejected = outside(item->lower, item->upper, item->flags,
                                       xlo, xhi, zlo, zhi, packed_ylo,
                                       packed_yhi, mask, value);

                *cursor = item->reference;
                if (rejected == 0)
                    ++cursor;
                ++item;
            }
            for (entry = tile->head; entry; entry = entry->next) {
                int rejected = outside(entry->lower, entry->upper, entry->flags,
                                       xlo, xhi, zlo, zhi, packed_ylo,
                                       packed_yhi, mask, value);

                *cursor = &entry->flags;
                if (rejected == 0)
                    ++cursor;
            }
            xlo -= 512;
            xhi -= 512;
        }
        row += grid->width;
        zlo = (int)((unsigned int)zlo - (512U << 10));
        zhi = (int)((unsigned int)zhi - (512U << 10));
    }
    return cursor - out;
}

/* Local linked comparison at LEVEL_01: 1040 of 1028 bytes, 247 differing words, first at +0xC.
 * Recover the tile traversal induction variables and recheck the six named math calls.
 */
