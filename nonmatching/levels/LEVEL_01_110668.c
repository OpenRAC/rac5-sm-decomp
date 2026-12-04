/* USA LEVEL_01.REL:0x110668, 828 bytes. Loads a grid collision image and remaps the existing triangle material tags.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 740 linked bytes,
 * 204 differing words by position, first differing byte +0x0.
 * Reopen when the next source hypothesis can be tested. Find any original diagnostic use for the unrecognized-tag set, then decide how to recover the scratch-frame difference without introducing a dead buffer.
 */

typedef struct Vector {
    float x, y, z;
} Vector;

typedef struct CollisionTag {
    unsigned int id;
    unsigned short flags;
    unsigned char reserved[10];
} CollisionTag;

typedef struct Triangle {
    unsigned char reserved[0x48];
    union {
        unsigned int id;
        struct {
            unsigned short flags, index;
        } tag;
    } material;
} Triangle;

typedef struct GridMetadata {
    unsigned int words[4];
} GridMetadata;

typedef struct GridImage {
    char magic[4];
    int version;
    int vertex_count, triangle_count;
    int reserved_10;
    int cell_count;
    int dimensions[3];
    Vector step, lower, upper;
    GridMetadata metadata;
} GridImage;

typedef struct Grid {
    int vertex_count, triangle_count;
    Vector *vertices;
    Triangle *triangles;
    unsigned short *cell_lengths;
    unsigned short **cells;
    void *cell_storage;
    int dimensions[3];
    Vector step, lower, upper, extent;
    GridMetadata metadata;
    unsigned int flags;
} Grid;

extern char D_00217698[];
extern char D_002176B8[];
extern int D_00206DA0;
extern CollisionTag *D_00206DA4;
extern void *func_10F7A0(int size, int category, char *file, int line);
extern void func_110C88(char *record);
extern int memcmp(const void *left, const void *right, unsigned int count);

Grid *func_110668(GridImage *image)
{
    Grid *grid;
    int i;

    if (!D_00206DA4)
        return 0;
    grid = func_10F7A0(sizeof(*grid), 0xd, D_00217698, 0xa7);
    if (!grid)
        return 0;
    grid->vertices = 0;
    grid->triangles = 0;
    grid->cell_lengths = 0;
    grid->cells = 0;
    grid->cell_storage = 0;
    grid->flags = 0;
    if (memcmp(image->magic, D_002176B8, 4) || image->version != 8 || !image->triangle_count)
        goto fail;

    grid->vertices = (Vector *)(image + 1);
    grid->triangles = (Triangle *)(grid->vertices + image->vertex_count);
    if (image->cell_count) {
        unsigned short *cell;
        grid->cell_storage = grid->triangles + image->triangle_count;
        grid->cell_lengths = grid->cell_storage;
        grid->cells = func_10F7A0(image->cell_count * sizeof(*grid->cells), 0xd, D_00217698, 0xe5);
        if (!grid->cells)
            goto fail;
        cell = grid->cell_lengths + image->cell_count;
        for (i = 0; i < image->cell_count; i++) {
            grid->cells[i] = cell;
            cell += grid->cell_lengths[i];
        }
    }
    grid->dimensions[0] = image->dimensions[0];
    grid->dimensions[1] = image->dimensions[1];
    grid->dimensions[2] = image->dimensions[2];
    grid->step = image->step;
    grid->lower = image->lower;
    grid->upper = image->upper;
    grid->metadata = image->metadata;
    grid->extent.x = grid->upper.x - grid->lower.x;
    grid->extent.y = grid->upper.y - grid->lower.y;
    grid->extent.z = grid->upper.z - grid->lower.z;
    grid->vertex_count = image->vertex_count;
    grid->triangle_count = image->triangle_count;
    for (i = 0; i < grid->triangle_count; i++) {
        Triangle *triangle = &grid->triangles[i];
        int tag;

        for (tag = 0; tag < D_00206DA0; tag++) {
            if (triangle->material.id < D_00206DA4[tag].id)
                break;
            if (triangle->material.id == D_00206DA4[tag].id) {
                triangle->material.tag.index = tag;
                triangle->material.tag.flags = D_00206DA4[tag].flags;
                goto next_triangle;
            }
        }
        triangle->material.tag.flags = 0;
        triangle->material.tag.index = 0;
    next_triangle:
        continue;
    }
    return grid;

fail:
    func_110C88((char *)grid);
    return 0;
}
