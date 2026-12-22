/* RAC5 role
 * Symbol: func_01D8D8
 * Name: SweepGridTriangles
 * Kind: descriptive
 * Subsystem: Collision / Grid
 * Confidence: high
 * Behavior: Converts the box given by two points into a range of grid cells
 *   and walks those cells. For every triangle index listed in a cell it calls
 *   func_01D7C0, which returns the travel length shortened by that triangle,
 *   and passes the shortened length on to the next test. It returns the final
 *   length, or the unchanged one when the box lies outside the grid.
 * Evidence: func_123FF0 fills the eight cell bounds and strides from the
 *   grid header, and the indices select 0x4C-byte triangle records of the same
 *   grid. The table passed as the fourth argument of func_01D7C0 is only
 *   assumed to hold the triangle points.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x01D8D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x01D8D8 */
typedef struct Triangle {
    char pad_00[0x4C];
} Triangle;

typedef struct Grid {
    char pad_00[8];
    char *points;
    Triangle *triangles;
    unsigned short *counts;
    unsigned short **lists;
} Grid;

extern int func_123FF0(int *x0, int *x1, int *xs, int *y0, int *y1, int *ys, int *z0, int *z1, Grid *grid, float *p, float *q);
extern float func_01D7C0(float *p, float *d, void *a, void *b, float len, float r);

float func_01D8D8(float *from, float *dir, float *lo, float *hi, float len, float radius, Grid *grid)
{
    int x0;
    int x1;
    int xs;
    int y0;
    int y1;
    int ys;
    int z0;
    int z1;
    int x;
    int y;
    int z;

    if (func_123FF0(&x0, &x1, &xs, &y0, &y1, &ys, &z0, &z1, grid, lo, hi)) {
        Triangle *triangles = grid->triangles;
        char *points = grid->points;

        for (x = x0; x != x1; x += xs) {
            for (y = y0; y != y1; y += ys) {
                unsigned short *counts = &grid->counts[x + y];
                unsigned short **lists = &grid->lists[x + y];

                for (z = z0; z != z1; z++) {
                    int count = counts[z];
                    unsigned short *list = lists[z];
                    int i;

                    for (i = 0; i < count; i++) {
                        len = func_01D7C0(from, dir, &triangles[list[i]], points, len, radius);
                    }
                }
            }
        }
    }
    return len;
}
