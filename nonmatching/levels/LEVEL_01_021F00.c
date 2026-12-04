/* USA LEVEL_01.REL 0x021F00, 700-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 564 bytes with 174 differing words,
 * first difference +0x0 in LEVEL_01.
 * Reconstruct the cursor/base lifetime and verify the live F12 value in each
 * caller, then rerun with explicit binding evidence for the two range-specific
 * paths.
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

extern int func_1161A0(float, float *, Hit *, unsigned int *, Vec3 *, Vec3 *, Grid *,
                       unsigned short);
extern int func_095EA8(Entry **, Region *, Vec3 *, Vec3 *, int, int, float);
extern int func_1168D8(float, float *, Hit *, unsigned int *, Vec3 *, Vec3 *,
                       Mesh *, Obj *, unsigned int);
extern int func_01FF48(float, float *, Hit *, Vec3 *, Vec3 *, void *, int, Obj *);

int func_021F00(float *distance, Hit *hit, Vec3 *start, Vec3 *direction,
                int include, int exclude, Obj *ignore, float limit)
{
    Entry **cursor, **item;
    int region;
    int found = 0;

    if (func_1161A0(limit, &limit, hit, &hit->surface.bits, start, direction, D_00206D9C, 0)) {
        found = 1;
        hit->kind = 1;
    }
    cursor = D_0022F7C8;
    for (region = 0; region < 2; region++)
        cursor += func_095EA8(cursor, &D_0022F6F8[region], start, direction,
                              include, exclude, limit);
    for (item = D_0022F7C8; item != cursor; item++) {
        Entry *entry = *item;
        Obj *obj = entry->object;
        Mesh *mesh = 0;
        Descriptor *descriptor = 0;

        if (entry->kind == 2 && obj == ignore)
            continue;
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
            if (func_01FF48(limit, &limit, hit, start, direction, descriptor->data,
                            descriptor->count, obj)) {
                found = 1;
                hit->kind = entry->kind;
                hit->surface.fields.flags = 0;
                hit->object = entry->object;
                hit->surface.fields.detail = 0;
            }
        } else if (mesh != 0 &&
                   func_1168D8(limit, &limit, hit, &hit->surface.bits,
                               start, direction, mesh, obj, 0)) {
            found = 1;
            hit->kind = entry->kind;
            hit->object = entry->object;
        }
    }
    *distance = limit;
    return found;
}
