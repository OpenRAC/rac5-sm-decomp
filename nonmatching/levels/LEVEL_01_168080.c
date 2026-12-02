/* USA LEVEL_01 [0x168080, 0x168170). Object update hook stored at
 * offset 0xDC in the record pointed to by the object at offset 0x48.
 * Isolated link pending. Compare the vector copy shape and shared scale lifetime.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad[0x10];
    float scale;
} Model;

typedef struct {
    char pad[0x1C];
    Model *model;
} Geometry;

typedef struct {
    char pad[4];
    Geometry *geometry;
    char rest[0x2C];
} ModelSlot;

typedef struct {
    char pad[4];
    ModelSlot *slots;
} ObjectClass;

typedef struct {
    char pad[0x80];
    Vec3 offset80;
    char pad8c[4];
    Vec3 offset90;
} State;

typedef struct {
    char pad[0x40];
    ObjectClass *type;
    unsigned char slot;
    char pad45[0xF];
    State *state;
} Obj;

extern char *func_08BD68(unsigned int index, int enabled);

static inline void CopyVec3(Vec3 *dst, const Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void ScaleVec3(Vec3 *value, float scale)
{
    value->x *= scale;
    value->y *= scale;
    value->z *= scale;
}

void func_168080(Obj *object)
{
    State *state = object->state;
    float scale;

    CopyVec3(&state->offset80, (const Vec3 *)func_08BD68(6, 1));
    scale = object->type->slots[object->slot].geometry->model->scale;
    ScaleVec3(&state->offset80, scale);
    CopyVec3(&state->offset90, (const Vec3 *)func_08BD68(13, 1));
    ScaleVec3(&state->offset90, scale);
}
