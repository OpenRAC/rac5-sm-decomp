/* RAC5 role
 * Symbol: func_1015E8
 * Name: DrawTintedBatch
 * Kind: descriptive
 * Subsystem: Rendering / Lightweight models
 * Confidence: high
 * Behavior: Builds draw records for every visible item in the lists of one
 *   batch. The global ambient color is read once. Each item's sphere is tested
 *   against five clip planes, and the result is stored in the item. A visible
 *   item gets its color mixed with the ambient color by its own tint, a copy
 *   of its matrix scaled by the batch scale, and one 0x90-byte record filled
 *   by func_029CF8. It stops when the record pool is full, then moves the pool
 *   cursor and submits the new records with func_02AC00.
 * Evidence: The planes come from D_0014ADC0, which
 *   DISPLAY_SetVisibilityPlanes sets, func_029CF8 and func_02AC00 belong to
 *   the LW_Model sources, and D_0017B278 holds the record cursor and end.
 *   func_060200 is read as a light lookup at the item's position, which is not
 *   proven here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1015E8, LEVEL_21.REL + 0x1015E8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1015E8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 pos;
} Matrix;

typedef struct Item {
    struct Item *next;
    char pad04[0xBC];
    Matrix matrix;
    unsigned char bF0;
    unsigned char visible;
    char padF2[0x136];
    float radius;
    char pad22C[8];
    float tint;
} Item;

typedef struct List {
    struct List *next;
    char pad04[8];
    Item **items;
} List;

typedef struct {
    char pad00[8];
    List *lists;
    char pad0C[0x10];
    int model[6];
    char mesh[0x2C];
    float scale;
} Batch;

typedef struct {
    char bytes[0x90];
} Record;

typedef struct {
    char pad0000[0x1A9C];
    Record *next;
    Record *end;
} RecordPool;

typedef struct {
    float x, y, z, d;
} Plane;

typedef struct {
    char pad00[0x60];
    Plane planes[5];
} ClipPlanes;

extern unsigned int *D_0015B710;
extern ClipPlanes *D_0014ADC0;
extern RecordPool D_0017B278;
extern float sqrtf(float x);
extern void func_0ECD00(Matrix *out, void *unused, const Matrix *in, float sx, float sy, float sz);
extern int func_060200(Vec3 *pos, float radius);
extern void func_029CF8(Record *record, void *mesh, Matrix *matrix, Vec3 *pos, unsigned int color, int light, float inverse);
extern void func_02AC00(int pass, Record *records, int count, char *mesh, int *model, int table, int extra);

static __inline__ int TestPlanes(const Vec3 *pos, float inner, float outer)
{
    float x = pos->x;
    float y = pos->y;
    float z = pos->z;
    int result = 3;
    const ClipPlanes *clip = D_0014ADC0;
    const Plane *plane = clip->planes;
    const Plane *end = clip->planes + 5;

    do {
        float d = x * plane->x + y * plane->y + z * plane->z + plane->d;

        if (d < outer)
            return 0;
        if (d < inner)
            result &= ~1;
        plane++;
    } while (plane != end);
    return result;
}

static __inline__ float InverseLength(const Vec3 *a)
{
    float length = sqrtf(a->x * a->x + a->y * a->y + a->z * a->z);

    return 1.0f / length;
}

static __inline__ unsigned int PackColor(int r, int g, int b)
{
    return 0xFF000000 | (b << 16) | (g << 8) | r;
}

void func_1015E8(Batch *batch)
{
    int *model = batch->model;
    char *mesh = batch->mesh;
    float scale = batch->scale;
    unsigned int ambient = *D_0015B710;
    float red = (float)(int)((ambient & 0xFF) - 255);
    float green = (float)((ambient >> 8) & 0xFF);
    float blue = (float)((ambient >> 16) & 0xFF);
    Record *first = D_0017B278.next;
    int room = D_0017B278.end - first;
    Record *end = first + room;
    Record *record = first;
    List *list;
    int count;

    if (record >= end)
        return;
    for (list = batch->lists; list != 0; list = list->next) {
        Item *item;

        for (item = *list->items; item != 0; item = item->next) {
            float radius = item->radius * 10.0f;
            int visible;

            visible = TestPlanes(&item->matrix.pos, -radius, -(item->radius * 20.0f));
            item->visible = visible;
            if (visible & 1) {
                float tint = item->tint;
                unsigned int color = PackColor((int)(red * tint + 255.0f), (int)(green * tint), (int)(blue * tint));
                Matrix matrix;
                float inverse;
                int light;

                func_0ECD00(&matrix, 0, &item->matrix, scale, scale, scale);
                inverse = InverseLength(&matrix.axis[2]);
                light = func_060200(&item->matrix.pos, radius);
                func_029CF8(record, mesh, &matrix, &matrix.pos, color, light, inverse);
                record++;
                if (record == end)
                    break;
            }
        }
    }
    count = record - first;
    D_0017B278.next += count;
    if (count > 0)
        func_02AC00(0, first, count, mesh, model, 0, 0);
}
