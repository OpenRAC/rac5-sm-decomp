/* RAC5 role
 * Symbol: func_150900
 * Name: StoreDistantObjectsInGrid
 * Kind: descriptive
 * Subsystem: Pokitaru / Object grid
 * Confidence: medium
 * Behavior: Walks every object list and looks at the objects of type 2. When
 *   the cell of an object lies outside the active cell range, the object is
 *   written into a free grid record, with its position quantised inside a 16
 *   unit cell, a flag bit and three kind bits, and the record is linked at the
 *   head of its cell list. The object is then removed by copying the last
 *   object of the list over it, also when no free record is left. At the end
 *   the list counts are updated and the dirty byte of the grid is cleared.
 * Evidence: func_1507F8 returns the list head for a cell, and the cell
 *   corner is computed from the grid origin with 16 units per cell. The free
 *   list ends at 0xFFF. What objects of type 2 are is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x150900; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x150900 */
typedef struct {
    float x, y, z, w;
} Vec4;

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
    Vec4 pos;
    int active;
    char pad14[0x14];
    int cellX;
    int cellZ;
    char pad30[0x2C];
} Place;

typedef struct {
    unsigned short type;
    unsigned short kind;
    char pad04[0x24];
    Place place;
} Entity;

typedef struct List {
    struct List *next;
    char pad04[8];
    Entity *entities;
    int count;
} List;

typedef struct {
    char pad0000[0x22C];
    List *lists;
    char pad0230[0x264];
    unsigned char dirty;
    char pad0495[7];
    Cell cells[1024];
    int freeCell;
    char pad1CA0[0xC];
    Vec4 origin;
    char pad1CBC[8];
    Vec4 scale;
    char pad1CD4[8];
    Box box;
} Grid;

extern Grid D_003ACA68;

extern unsigned short *func_1507F8(int x, int z);

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ int Max(int a, int b)
{
    return a < b ? b : a;
}

static __inline__ void SetCell(Cell *cell, int active, int kind, int x, int y, int z)
{
    x = Min(x, 0xFF);
    y = Min(y, 0xFFFF);
    z = Min(z, 0xFF);
    x = Max(x, 0);
    y = Max(y, 0);
    z = Max(z, 0);
    cell->x = x;
    cell->y = y;
    cell->z = z;
    cell->active = active;
    cell->kind = kind;
}

static __inline__ void AddToGrid(Entity *e, Place *place, int cellX, int cellZ)
{
    int index = D_003ACA68.freeCell;
    Cell *cell;
    unsigned short *first;
    float x, y, z;
    int ix, iy, iz;

    if (index != 0xFFF) {
        cell = &D_003ACA68.cells[index];
        D_003ACA68.freeCell = cell->next;
        first = func_1507F8(cellX, cellZ);
        cell->next = *first;
        *first = index;
        x = D_003ACA68.origin.x + (float)cellX * 16.0f;
        y = D_003ACA68.origin.y;
        z = D_003ACA68.origin.z + (float)cellZ * 16.0f;
        ix = (int)((place->pos.x - x) * D_003ACA68.scale.x);
        iy = (int)((place->pos.y - y) * D_003ACA68.scale.y);
        iz = (int)((place->pos.z - z) * D_003ACA68.scale.z);
        SetCell(cell, place->active != 0, e->kind, ix, iy, iz);
    }
}

void func_150900(void)
{
    int minX = D_003ACA68.box.x0;
    int minZ = D_003ACA68.box.z0;
    int maxX = D_003ACA68.box.x1;
    int maxZ = D_003ACA68.box.z1;
    List *list;
    Entity *e;
    Entity *end;

    for (list = D_003ACA68.lists; list != 0; list = list->next) {
        e = list->entities;
        end = e + list->count;
        while (e != end) {
            Place *place = &e->place;
            int cellX, cellZ;

            if (e->type == 2) {
                cellX = place->cellX;
                cellZ = place->cellZ;
                if ((maxZ < cellZ) | ((cellX < minX) | (maxX < cellX) | (cellZ < minZ))) {
                    AddToGrid(e, place, cellX, cellZ);
                    end--;
                    *e = *end;
                } else {
                    e++;
                }
            } else {
                e++;
            }
        }
        list->count = end - list->entities;
    }
    D_003ACA68.dirty = 0;
}
