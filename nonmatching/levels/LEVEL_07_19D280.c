/* USA LEVEL_07_19D280, 2 December 2026.
 * pinned links 880/892 bytes with 207 differing words from +0x00.
 * Reopen with the original transform snapshot and asset lookup inlining.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 basis[3];
    Vec4 position;
} Transform;

typedef struct {
    char pad_00[0xC];
    void *mesh;
    void *animation;
    void *collision;
    char pad_18[0x1C];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants;
    char pad_08[0x37];
    unsigned char special;
} ClassInfo;

typedef struct {
    char pad_00[0x24];
    unsigned int tag;
    char pad_28[0x1C];
} Asset;

typedef struct {
    char pad_00[0x34];
    Asset *assets;
    unsigned int count;
} AssetTable;

typedef struct Object Object;
typedef struct {
    unsigned short id;
    unsigned char mode;
    unsigned char grid;
    Object *source;
    Transform original;
    float axis_x, axis_y, axis_z;
    float progress;
    float speed;
} State;

struct Object {
    Transform transform;
    ClassInfo *class_info;
    unsigned char variant;
    char pad_45[0xF];
    unsigned int *links;
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0x10];
    unsigned int mode_flags;
};

typedef struct {
    char data[0x68];
} Grid;

extern unsigned char *D_0021B094;
extern AssetTable *D_0021B090;
extern Asset *D_0021D094;
extern Grid D_00244FF8[];

extern unsigned int func_027810(int index, unsigned int bit);
extern int func_083F28(void *lo, void *hi, void *object);
extern void func_0970F8(Grid *grid, State *state, Vec4 *lo, Vec4 *hi, unsigned int flags);

static __inline__ int ResolveLink(unsigned int *slot)
{
    unsigned int offset = *slot;
    Object *linked;

    if (offset != 0) {
        linked = (Object *)(D_0021B094 + offset);
        if (linked->class_info != 0) {
            *slot = (unsigned int)linked;
            return 1;
        }
        *slot = 0;
    }
    return 0;
}

static __inline__ Asset *FindAsset(unsigned int tag)
{
    AssetTable *table = D_0021B090;
    unsigned int count = table->count;
    Asset *asset;
    unsigned int i;

    if (count != 0) {
        asset = table->assets;
        for (i = 0; i < count; ++i, ++asset) {
            if (asset->tag == tag) {
                return asset;
            }
        }
    }
    return 0;
}

static __inline__ void CopyTransform(Transform *out, const Transform *in)
{
    out->basis[2].x = in->basis[2].x;
    out->basis[2].y = in->basis[2].y;
    out->basis[2].z = in->basis[2].z;
    out->basis[2].w = in->basis[2].w;
    out->basis[0].x = in->basis[0].x;
    out->basis[0].y = in->basis[0].y;
    out->basis[0].z = in->basis[0].z;
    out->basis[0].w = in->basis[0].w;
    out->basis[1].x = in->basis[1].x;
    out->basis[1].y = in->basis[1].y;
    out->basis[1].z = in->basis[1].z;
    out->basis[1].w = in->basis[1].w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

int func_19D280(Object *object)
{
    unsigned int *links = object->links;
    State *state = object->state;
    Vec4 lo, hi;
    int grid;
    unsigned int flags;
    Variant *variant;

    object->mode_flags = (object->mode_flags & 0xFFF0FFFF) | 0x20000;
    if (!ResolveLink(&links[1]) || !ResolveLink(&links[0])) {
        return 0;
    }

    D_0021D094 = FindAsset(0xF44DD93F);
    CopyTransform(&state->original, &object->transform);
    state->axis_x = object->transform.basis[1].x;
    state->axis_y = object->transform.basis[1].y;
    state->axis_z = object->transform.basis[1].z;
    state->progress = 0.0f;
    state->speed = 0.0f;
    if (func_027810(0x32, 2)) {
        object->flags |= 0x10;
        CopyTransform(&object->transform, &((Object *)links[1])->transform);
    }

    state->mode = 2;
    state->source = object;
    state->id = 0xFFFF;
    variant = &object->class_info->variants[object->variant];
    flags = (object->flags & 0x1420) | 1;
    if (variant->mesh != 0) {
        flags |= 0x80;
    }
    if (variant->animation != 0) {
        flags |= 0x100;
    }
    if (variant->collision != 0) {
        flags |= 0x200;
    }
    if (object->class_info->special == 1) {
        flags |= 0x800;
    }
    if (object->flags & 8) {
        flags |= 0x400;
    }
    if (func_083F28(&lo, &hi, object) != 0) {
        grid = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        state->grid = grid;
        func_0970F8(&D_00244FF8[grid], state, &lo, &hi, flags);
    }
    return 1;
}
