/* USA LEVEL_01.REL 0x0221C0, 736-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 604 bytes with 176 differing words,
 * first difference +0x0 in LEVEL_01.
 * Compare the grid and descriptor output layouts with the 1DBE68 caller, then
 * reuse the measured two-region traversal from a qualified body.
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
extern Grid *D_00206D9C;

extern int func_113E90(float, float *, Vec3 *, Hit *, unsigned int *, Vec3 *, Grid *,
                       unsigned int);
extern int func_095AA0(Entry **, Region *, Vec3 *, Vec3 *, int, int);
extern int func_112F58(float, float *, Vec3 *, Hit *, unsigned int *, Vec3 *, Mesh *,
                       Obj *, unsigned short);
extern int func_01EF20(float, float *, Vec3 *, Hit *, Vec3 *, void *, int, Obj *);

int func_0221C0(float radius, float *distance, Vec3 *point, Hit *hit, Vec3 *center,
                int include, int exclude)
{
    Vec3 low, high;
    Entry **cursor, **item;
    int region;
    int found = 0;

    if (func_113E90(radius, distance, point, hit, &hit->surface.bits,
                    center, D_00206D9C, 0)) {
        found = 1;
        hit->kind = 1;
    }

    high.x = center->x + radius;
    high.y = center->y + radius;
    high.z = center->z + radius;
    low.x = center->x - radius;
    low.y = center->y - radius;
    low.z = center->z - radius;
    cursor = D_0022F7C8;
    for (region = 0; region < 2; region++)
        cursor += func_095AA0(cursor, &D_0022F6F8[region], &low, &high, include, exclude);
    for (item = D_0022F7C8; item != cursor; item++) {
        Entry *entry = *item;
        Obj *obj = entry->object;
        Mesh *mesh = 0;
        Descriptor *descriptor = 0;

        if (entry->kind == 2) {
            ModelEntry *slot = &obj->model->entries[obj->entry_index];

            mesh = slot->mesh;
            descriptor = slot->primary;
        } else if (entry->kind == 3 || entry->kind == 4) {
            mesh = obj->model->mesh;
        }
        if (entry->kind == 2) {
            Descriptor *alternate = obj->model->entries[obj->entry_index].alternate;

            if (alternate != 0)
                descriptor = alternate;
        }
        if (descriptor != 0) {
            if (func_01EF20(radius, distance, point, hit, center, descriptor->data,
                            descriptor->count, obj)) {
                found = 1;
                hit->kind = entry->kind;
                hit->surface.fields.flags = 0;
                hit->object = entry->object;
                hit->surface.fields.detail = 0;
            }
        } else if (mesh != 0 &&
                   func_112F58(radius, distance, point, hit, &hit->surface.bits,
                               center, mesh, obj, 0)) {
            found = 1;
            hit->kind = entry->kind;
            hit->object = entry->object;
        }
    }
    return found;
}
