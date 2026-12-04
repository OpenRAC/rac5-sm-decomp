/* Retained reconstruction for LEVEL_02.REL [0x169208, 0x169508).
 *
 * The pinned SN link emitted 836 of 768 bytes. 199 words differ. First difference +0x4.
 *
 * All three callers ignore the return. The mode-zero path reuses existing slots before
 * looking for free slots, then updates collision bounds and the event byte.
 *
 * Recover the original shared-slot search and target registration control flow. Confirm the
 * secondary-grid payload contract of 09BC40 before changing the node layout.
 */

typedef struct Object Object;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Object *object;
    void *path;
    char pad08[8];
    float first_weight, second_weight;
    char pad18[4];
} PrimarySlot;

typedef struct {
    Object *object;
    char pad04[8];
    unsigned char state;
    char pad0d[3];
} SecondarySlot;

typedef struct {
    char pad00[0xf];
    unsigned char grid;
    unsigned int field_10;
    unsigned int field_14;
    char pad18[8];
    unsigned int field_20;
    unsigned int field_24;
    char pad28[4];
    unsigned char edge;
    char pad2d[0xb];
} Path;

typedef struct {
    char pad00[0x10];
    Object *primary_group;
    char pad14[4];
    Object *secondary_group;
    char pad1c[4];
    Path path;
    unsigned char primary_slot;
    char pad59;
    unsigned char secondary_slot;
    unsigned char edge_slot;
    unsigned char field_5c;
    unsigned char field_5d;
    unsigned char event_bit;
} State;

typedef struct {
    char pad00[0xc];
    int solid;
    void *effect;
    void *trigger;
    char pad18[0x1c];
} CollisionPart;

typedef struct {
    char pad00[4];
    CollisionPart *parts;
    char pad08[0x37];
    unsigned char inherit;
} ObjectClass;

typedef struct {
    unsigned int head;
    char pad04[6];
    unsigned char kind;
    char pad0b[5];
    Object *owner;
    unsigned int field_14;
} Node;

typedef struct {
    char pad00[4];
    Node node;
    char pad1c[0x1c];
    Vec3 value;
} Work;

struct Object {
    char pad00[0x40];
    ObjectClass *class_info;
    unsigned char part;
    unsigned char mode;
    char pad46[0xe];
    void *state;
    Work *work;
    char pad5c[8];
    unsigned int flags;
    char pad68[8];
    unsigned int field_70;
};

typedef struct {
    char bytes[0x68];
} Grid;

extern Vec3 D_0022CDF8;
extern Grid D_00246BF8[2];
extern void func_16B840(Object *, unsigned char, unsigned char);
extern void func_1698B8(Object *, int, int);
extern int func_088610(Vec4 *, Vec4 *, Object *);
extern void func_09BC40(Grid *, Path *, Vec4 *, Vec4 *, unsigned int);
extern void func_027C68(int, unsigned char, unsigned char);

void func_169208(Object *object)
{
    State *state;
    PrimarySlot *primary;
    SecondarySlot *secondary;
    unsigned int i;
    unsigned char j;
    Work *work;

    if (object->mode != 0)
        return;
    state = object->state;
    primary = state->primary_group->state;
    for (i = 0; i < 8; i++) {
        if (primary[i].object == object)
            break;
    }
    if (i == 8) {
        for (i = 0; i < 8; i++) {
            if (primary[i].object == 0) {
                primary[i].second_weight = 0.3f;
                primary[i].path = &state->path;
                primary[i].object = object;
                primary[i].first_weight = 0.3f;
                object->flags |= 0x10;
                break;
            }
        }
    }
    state->primary_slot = i < 8 ? i : 255;

    secondary = state->secondary_group->state;
    for (j = 1; j < 7; j++) {
        if (secondary[j].object == object)
            break;
    }
    if (j == 7) {
        for (j = 1; j < 7; j++) {
            if (secondary[j].object == 0) {
                secondary[j].state = 0;
                secondary[j].object = object;
                break;
            }
        }
    }
    state->edge_slot = 0;
    state->secondary_slot = j < 7 ? j : 255;
    func_16B840(object, 0, state->path.edge);
    func_1698B8(object, object->mode, 6);
    state->field_5c = 0;
    object->flags &= ~8u;
    state->field_5d = 0;
    object->field_70 = 0;
    work = object->work;
    work->value = D_0022CDF8;
    state->path.field_14 = 0;
    state->path.field_20 = 0;
    state->path.field_24 = 0;
    state->path.field_10 = 0;

    if (work->node.owner != object) {
        ObjectClass *info = object->class_info;
        CollisionPart *part = &info->parts[object->part];
        unsigned int flags = (object->flags & 0x1420) | 1;
        Vec4 low, high;

        work->node.owner = object;
        work->node.kind = 2;
        work->node.field_14 = 0;
        work->node.head = 0;

        if (part->solid)
            flags |= 0x80;
        if (part->effect)
            flags |= 0x100;
        if (part->trigger)
            flags |= 0x200;
        if (info->inherit == 1)
            flags |= 0x800;
        if (object->flags & 8)
            flags |= 0x400;
        if (func_088610(&low, &high, work->node.owner)) {
            unsigned int grid = high.xyz.x - low.xyz.x > 8.0f ||
                                high.xyz.z - low.xyz.z > 8.0f;
            state->path.grid = grid;
            func_09BC40(&D_00246BF8[grid], &state->path, &low, &high, flags | 0x10);
        }
    }

    func_027C68(0x18, (unsigned char)(1u << (state->event_bit & 31)), 0);
}
