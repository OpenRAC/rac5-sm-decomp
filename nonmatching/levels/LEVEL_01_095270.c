/*
 * USA LEVEL_01 collision-grid insertion. Coordinates are relative to the
 * grid origin. The midpoint chooses one X/Z bucket before the bounds are
 * quantized and packed into two words.
 */
typedef struct {
    float x, y, z;
} GridPoint;

typedef struct {
    unsigned short unknown[2];
    unsigned short first;
    unsigned short used;
} GridBucket;

typedef struct {
    unsigned int lower_bounds;
    unsigned int upper_bounds;
    unsigned short flags;
    unsigned short unknown;
    unsigned short *index;
} GridIndexEntry;

typedef struct {
    int columns;
    int rows;
    GridPoint origin;
    char pad14[0x10];
    float height;
    char pad28[0x14];
    float column_scale;
    float row_scale;
    GridPoint bound_scale;
    char pad50[0x10];
    GridBucket *buckets;
    GridIndexEntry *entries;
} IndexGrid;

extern float floorf(float);
extern float ceilf(float);

void func_095270(IndexGrid *grid, unsigned short *index,
                 const GridPoint *low, const GridPoint *high, unsigned int flags)
{
    float low_x = low->x - grid->origin.x;
    float low_y = low->y - grid->origin.y;
    float low_z = low->z - grid->origin.z;
    float high_x = high->x - grid->origin.x;
    float high_y = high->y - grid->origin.y;
    float high_z = high->z - grid->origin.z;
    int column, row, columns, bucket;
    int x_base, z_base;
    int x0, y0, z0, x1, y1, z1;
    GridPoint scale;

    if (grid->height <= low_y || high_y <= 0.0f)
        return;

    column = (int)floorf((low_x + high_x) * grid->column_scale);
    row = (int)floorf((low_z + high_z) * grid->row_scale);
    columns = grid->columns;
    if ((column < 0) | (columns - 1 < column) |
        (row < 0) | (grid->rows - 1 < row))
        return;

    scale = grid->bound_scale;
    z_base = row * 512 - 256;
    x_base = column * 512 - 256;
    x0 = (int)floorf(low_x * scale.x) - x_base;
    bucket = column + row * columns;
    x0 = x0 > 0 ? x0 : 0;
    y0 = (int)floorf(low_y * scale.y);
    y0 = y0 > 0 ? y0 : 0;
    z0 = (int)floorf(low_z * scale.z) - z_base;
    z0 = z0 > 0 ? z0 : 0;

    x1 = (int)ceilf(high_x * scale.x) - x_base;
    x1 = x1 <= 1022 ? x1 : 1023;
    y1 = (int)ceilf(high_y * scale.y);
    y1 = y1 <= 4094 ? y1 : 4095;
    z1 = (int)ceilf(high_z * scale.z) - z_base;
    z1 = z1 <= 1022 ? z1 : 1023;

    {
        GridBucket *cell = &grid->buckets[bucket];
        unsigned int slot = cell->first + cell->used;
        GridIndexEntry *entry;

        *index = slot;
        entry = &grid->entries[slot];
        entry->lower_bounds = (unsigned int)x0 | ((unsigned int)z0 << 10) |
                              ((unsigned int)y0 << 20);
        entry->upper_bounds = (unsigned int)x1 | ((unsigned int)z1 << 10) |
                              ((unsigned int)y1 << 20);
        entry->index = index;
        entry->flags = flags;
        cell->used++;
    }
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 704 of 764 retail bytes.
 * First differing word at +0x0 (stack frame size).
 * Recover coordinate and scale lifetimes across the eight floorf/ceilf calls and compare the bounds guard with its grid callers.
 */
