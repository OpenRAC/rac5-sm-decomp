/* USA LEVEL_01.REL 0x022A20, 556-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 464 bytes with 130 differing words,
 * first difference +0x0 in LEVEL_01.
 * Trace the descriptor and mesh result slots through caller 022C50 and recover
 * the region cursor lifetime that survives the call to 117578.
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
    Vec3 point;
    float distance;
} Slot;

extern Region D_0022F6F8[2];
extern Entry **D_0022F7C8;
extern Grid *D_00206D9C;

extern void func_117578(Slot *, float *, float, float *, Grid *, unsigned int);
extern int func_095AA0(Entry **, Region *, Vec3 *, Vec3 *, int, int);
extern void func_1171D0(Slot *, float *, float, Vec3 *, Mesh *, Obj *, unsigned short);
extern void func_0224A0(Slot *, float *, float, Vec3 *, void *, int, Obj *);

void func_022A20(float radius, Slot *slots, float *matrix, Vec3 *center,
                 int include, int exclude, unsigned int flags)
{
    Vec3 low, high;
    Entry **cursor, **item;
    int region;

    func_117578(slots, matrix, radius, &center->x, D_00206D9C, flags);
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

        switch (entry->kind) {
        case 2: {
            ModelEntry *slot = &obj->model->entries[obj->entry_index];

            mesh = slot->mesh;
            descriptor = slot->primary;
            break;
        }
        case 3:
        case 4:
            mesh = obj->model->mesh;
            break;
        }
        if (mesh != 0) {
            func_1171D0(slots, matrix, radius, center, mesh, obj, flags);
        } else if (descriptor != 0) {
            func_0224A0(slots, matrix, radius, center, descriptor->data, descriptor->count, obj);
        }
    }
}
