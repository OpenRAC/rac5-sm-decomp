/* RAC5 role
 * Symbol: func_168080
 * Name: UpdateDropshipBonePoints
 * Kind: descriptive
 * Subsystem: Moby / Dropship
 * Confidence: medium
 * Behavior: Update hook of a dropship. It reads the positions of bones 6 and
 *   13, scales them with the scale of the model of the object and stores them
 *   at +0x80 and +0x90 of the object state.
 * Evidence: func_08BD68 returns the transform of a bone, and the dropship
 *   activation at LEVEL_01:0x165E78 installs this body as the update function
 *   of the mover. What the two points are used for is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x168080; one complete USA placement
 */

/* LEVEL_01.REL:0x168080 */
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

static inline float GetScale(Obj *object)
{
    return object->type->slots[object->slot].geometry->model->scale;
}

void func_168080(Obj *object)
{
    State *state = object->state;
    float scale;

    CopyVec3(&state->offset80, (const Vec3 *)func_08BD68(6, 1));
    scale = GetScale(object);
    {
        float x = state->offset80.x * scale;
        float y = state->offset80.y * scale;
        float z = state->offset80.z * scale;

        state->offset80.x = x;
        state->offset80.y = y;
        state->offset80.z = z;
    }
    CopyVec3(&state->offset90, (const Vec3 *)func_08BD68(13, 1));
    {
        float x = state->offset90.x * scale;
        float y = state->offset90.y * scale;
        float z = state->offset90.z * scale;

        state->offset90.x = x;
        state->offset90.y = y;
        state->offset90.z = z;
    }
}
