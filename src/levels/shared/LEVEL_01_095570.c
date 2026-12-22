/* RAC5 role
 * Symbol: func_095570
 * Name: InsertIntoCollisionGrid
 * Kind: descriptive
 * Subsystem: Collision / Spatial grid
 * Confidence: high
 * Behavior: Files a node in a two-dimensional grid of linked lists. It
 *   measures the bounding box from the grid origin and picks the cell under
 *   the middle of the box, doing nothing when the box is above the ceiling,
 *   below the origin or outside the grid. It packs the lower and upper
 *   corners, relative to the cell, into two words of 10, 12 and 10 bits,
 *   stores the kind and inserts the node at the head of the cell's list.
 * Evidence: The cell list keeps a back link to the pointer that refers to
 *   each node, and the only callees are floorf and ceilf. The code is
 *   byte-identical in 20 level modules. The meaning of the kind value is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x095570, LEVEL_02.REL + 0x09BC40,
 *   LEVEL_03.REL + 0x0951A0 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x095570 */
typedef struct Node Node;

struct Node {
    Node *next;
    unsigned int low;
    unsigned int high;
    short kind;
    char pad0E[6];
    Node **link;
};

typedef struct {
    Node *first;
    int w04;
} Cell;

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
} Grid;

extern float floorf(float);
extern float ceilf(float);

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ int Max(int a, int b)
{
    return a > b ? a : b;
}

static __inline__ unsigned char Quantize(Grid *g, Node *n, float *lo, float *hi, int *index)
{
    float lx = lo[0] - g->origin[0];
    float ly = lo[1] - g->origin[1];
    float lz = lo[2] - g->origin[2];
    float hx = hi[0] - g->origin[0];
    float hy = hi[1] - g->origin[1];
    float hz = hi[2] - g->origin[2];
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

    n->low = x0 | (y0 << 20) | (z0 << 10);
    n->high = x1 | (y1 << 20) | (z1 << 10);
    *index = cz * width + cx;
    return 1;
}

void func_095570(Grid *g, Node *n, float *lo, float *hi, int kind)
{
    int index;
    Cell *cell;

    if (Quantize(g, n, lo, hi, &index)) {
        cell = &g->cells[index];
        n->kind = kind;
        n->next = cell->first;
        n->link = &cell->first;
        if (cell->first != 0)
            cell->first->link = &n->next;
        cell->first = n;
    }
}
