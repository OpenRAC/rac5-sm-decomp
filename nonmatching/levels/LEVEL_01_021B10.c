/* USA LEVEL_01.REL 0x021B10, 640-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 552 bytes with 152 differing words,
 * first difference +0x0 in LEVEL_01.
 * Recover the qualified quadword callee-save route on an accepted control and
 * trace the query record through both callees before retesting the collision
 * loop.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Mesh Mesh;
typedef struct Grid Grid;

typedef struct {
    unsigned char count;
    char pad[3];
    void *data;
} Descriptor;

typedef struct {
    char pad0[0xc];
    Descriptor *primary;
    Descriptor *alternate;
    Mesh *mesh;
    char pad18[0x1c];
} ModelEntry;

typedef struct {
    char pad0[4];
    ModelEntry *entries;
    Mesh *mesh;
} Model;

typedef struct {
    char pad0[0x40];
    Model *model;
    unsigned char entry_index;
} Obj;

typedef struct {
    char pad0[2];
    unsigned char kind;
    char pad3;
    Obj *object;
} Entry;

typedef struct {
    char bytes[0x68];
} Region;

typedef struct {
    Vec3 normal;
    union {
        unsigned int bits;
        struct {
            unsigned short flags, detail;
        } fields;
    } surface;
    Obj *object;
    int kind;
} Hit;

extern Region D_0022F6F8[2];
extern Entry **D_0022F7C8;

extern int func_095AA0(Entry **, Region *, Vec3 *, Vec3 *, int, int);
extern int func_117DE0(float *, Vec3 *, Hit *, unsigned int *, Vec3 *,
                       Vec3 *, Vec3 *, unsigned int, Mesh *, Obj *,
                       float, float, float);
extern int func_021608(float *, Vec3 *, Hit *, Vec3 *, Vec3 *, Vec3 *,
                       void *, int, Obj *, float, float);

int func_021B10(float *distance, Vec3 *point, Hit *hit, Vec3 *response,
                Vec3 *start, Vec3 *direction, Vec3 *low, Vec3 *high,
                unsigned int settings, int include, int exclude,
                float radius, float limit, float extra)
{
    Entry **cursor = D_0022F7C8;
    Entry **item;
    Entry *selected = 0;
    int region;

    for (region = 0; region < 2; region++)
        cursor += func_095AA0(cursor, &D_0022F6F8[region], low, high, include, exclude);
    for (item = D_0022F7C8; item != cursor; item++) {
        Entry *entry = *item;
        Obj *obj = entry->object;
        Mesh *mesh = 0;
        Descriptor *descriptor = 0;
        float next;

        if (entry->kind == 2) {
            ModelEntry *slot = &obj->model->entries[obj->entry_index];

            mesh = slot->mesh;
            descriptor = slot->primary;
        } else if (entry->kind == 3 || entry->kind == 4) {
            mesh = obj->model->mesh;
        }
        if (mesh != 0) {
            if (func_117DE0(&next, point, hit, &hit->surface.bits, response,
                            start, direction, settings, mesh, obj, radius, limit, extra)) {
                limit = next;
                selected = entry;
            }
        } else if (descriptor != 0 &&
                   func_021608(&next, point, hit, response, start, direction,
                               descriptor->data, descriptor->count, obj, radius, limit)) {
            limit = next;
            selected = entry;
            hit->surface.fields.flags = 0;
            hit->surface.fields.detail = 0;
        }
    }
    if (selected == 0)
        return 0;
    *distance = limit;
    hit->kind = selected->kind;
    hit->object = selected->object;
    return 1;
}
