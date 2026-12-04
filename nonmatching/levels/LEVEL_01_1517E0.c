/* LEVEL_01:0x1517E0 -- restore saved effects in newly visible cells. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x40];
    unsigned int first, second;
} QueryFlags;

typedef struct {
    int cell[4];
} Bounds;

enum { MIN_X, MIN_Z, MAX_X, MAX_Z };

typedef struct {
    unsigned char x, z;
    unsigned short y;
    unsigned short flags_link;
} CellEntry;

typedef struct {
    char pad00[0x22c];
    struct Batch *batches;
    char pad230[0x264];
    unsigned char refreshed;
    char pad495[7];
    CellEntry pool[1024];
    unsigned int free_head;
    int width, height;
    char pad1ca8[4];
    float origin[3];
    char pad1cb8[0xc];
    float quantize[3];
    float expand[3];
    Bounds bounds;
} Grid;

extern Grid D_00391B98;
extern int func_151368(int column, int row);

extern Bounds D_00393874;
extern QueryFlags D_00391B38;
extern void func_151390(int *bounds, float *position, float radius);
typedef struct Object Object;
extern Object *func_01CB70(float radius, Vec3 *position, int first, int second,
                           int mask, int hook);
extern void func_154620(int type, Vec3 *position, void *link);
extern void func_1547C0(int type, Vec3 *position);

int func_1517E0(void *position)
{
    Bounds current, saved;
    int row, column;

    func_151390(current.cell, position, 35.0f);
    if (current.cell[MIN_X] == D_00393874.cell[MIN_X] && current.cell[MIN_Z] == D_00393874.cell[MIN_Z] &&
        current.cell[MAX_X] == D_00393874.cell[MAX_X] && current.cell[MAX_Z] == D_00393874.cell[MAX_Z])
        return 0;

    saved = D_00391B98.bounds;
    for (row = current.cell[MIN_Z]; row <= current.cell[MAX_Z]; ++row) {
        int old_row = saved.cell[MIN_Z] <= row && row <= saved.cell[MAX_Z];

        for (column = current.cell[MIN_X]; column <= current.cell[MAX_X]; ++column) {
            unsigned short *head;
            unsigned int index, next;
            CellEntry *packed;

            if (old_row && saved.cell[MIN_X] <= column && column <= saved.cell[MAX_X])
                continue;
            head = (unsigned short *)(unsigned int)func_151368(column, row);
            index = *head;
            if (index == 0xfff)
                continue;

            do {
                Vec3 point;
                unsigned int type;

                packed = &D_00391B98.pool[index];
                type = (packed->flags_link >> 1) & 7;
                point.x = (D_00391B98.origin[0] + (float)column * 16.0f) + (float)packed->x * D_00391B98.expand[0];
                point.y = D_00391B98.origin[1] + (float)packed->y * D_00391B98.expand[1];
                point.z = (D_00391B98.origin[2] + (float)row * 16.0f) + (float)packed->z * D_00391B98.expand[2];
                if ((packed->flags_link & 1) == 0) {
                    func_154620(type, &point, 0);
                } else {
                    Object *link = func_01CB70(0.4f, &point, D_00391B38.first | 1,
                                               D_00391B38.second | 1, 0xffff, 0);
                    if (link == 0)
                        func_1547C0(type, &point);
                    else
                        func_154620(type, &point, link);
                }
                next = packed->flags_link >> 4;
                index = next;
            } while (next != 0xfff);

            packed->flags_link = (packed->flags_link & 15) | (D_00391B98.free_head << 4);
            D_00391B98.free_head = *head;
            *head = 0xfff;
        }
    }

    D_00393874 = current;
    return 1;
}

/* Isolated link at LEVEL_01.REL 0x1517E0 with pinned / gnu-ee-trial:
 * 868 of 908 bytes, 217 differing words, first at +0x0.
 * Establish an independent data-role control for the grid and recover the
 * retail stack and bounds lifetime before trying alternate compiler routes.
 */
