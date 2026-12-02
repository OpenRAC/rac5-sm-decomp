/* 448 bytes at five USA placements with divpad, first difference +0x10.
 * Revisit the normalized vector lifetime across sqrtf and fallback selection.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int type;
    float s[9];
} Shape;

typedef struct {
    unsigned char count;
    char pad_01[3];
    Shape *shapes;
} ShapeList;

typedef struct {
    char pad_00[0x10];
    ShapeList *collision;
    char pad_14[0x20];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
} Model;

typedef struct Object Object;

struct Object {
    char pad_00[0x40];
    Model *model;
    unsigned char model_index;
};

typedef struct {
    Object *object;
    char pad_04[0x18];
} SearchSlot;

typedef struct {
    char pad_00[0x58];
    SearchSlot *slots;
} Search;

extern Vec3 D_00230D88;
extern float sqrtf(float);
extern int func_01FEF0(float scale, int a, int b, Shape *items, int n, float *v);

Object *func_16A388(Search *search, Object *exclude, const Vec3 *start, const Vec3 *end)
{
    Vec3 delta;
    Vec3 direction;
    float length_squared;
    float length;
    int i;

    delta.x = end->x - start->x;
    delta.y = end->y - start->y;
    delta.z = end->z - start->z;
    length_squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (length_squared < 2.3841858e-7f) {
        direction.x = D_00230D88.x;
        direction.y = D_00230D88.y;
        direction.z = D_00230D88.z;
        length = 0.0f;
    } else {
        float reciprocal;

        length = sqrtf(length_squared);
        reciprocal = 1.0f / length;
        direction.x = reciprocal * delta.x;
        direction.y = reciprocal * delta.y;
        direction.z = reciprocal * delta.z;
    }

    for (i = 0; i < 12; i++) {
        Object *object = search->slots[i].object;

        if (object != 0 && object != exclude) {
            ShapeList *list = object->model->entries[object->model_index].collision;

            if ((unsigned char)func_01FEF0(length, (int)start, (int)&direction,
                                           list->shapes, list->count, (float *)object))
                return object;
        }
    }
    return 0;
}
