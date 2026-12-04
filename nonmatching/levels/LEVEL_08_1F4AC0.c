/* USA LEVEL_08_1F4AC0, 2 December 2026.
 * pinned links 736/760 bytes with 182 differing words from +0x00.
 * Reopen with an accepted asset-lookup initializer showing the search loop,
 * child cleanup paths and segment-grid construction in one function.
 */
typedef struct {
    float x, y, z;
} Vec3;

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
    Vec3 lo_offset;
    Vec3 hi_offset;
    unsigned char found_grid;
    unsigned char pad_21;
    unsigned short flags;
} Segment;

typedef struct {
    Object *left;
    Object *right;
    Segment segment;
} State;

typedef union {
    float m[16];
    struct {
        float basis[12];
        Vec3 position;
        float w;
    } pose;
} Mat4;

struct Object {
    Mat4 transform;
    ClassInfo *class_info;
    unsigned char variant;
    char pad_45[0x13];
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xE];
    unsigned char range_76;
    unsigned char range_77;
};

extern AssetTable *D_0024FC50;
extern Vec3 D_00276E00;
extern Vec3 D_00276E10;
extern char D_0027E978[][0x68];

extern Object *func_0844E0(Asset *asset, unsigned int tag, Object *owner, int count);
extern void func_0845F8(Object *child, int reason);
extern void func_084758(Object *child);
extern void func_137108(Vec3 *out, Mat4 *matrix, Vec3 *point);
extern void func_013450(Segment *segment, Object *object, int mode, int flags);
extern void func_09D190(void *grid, Segment *segment, Vec3 *lo, Vec3 *hi, unsigned int flags);

static __inline__ Asset *FindAsset(unsigned int tag)
{
    AssetTable *table = D_0024FC50;
    unsigned int count = table->count;
    Asset *asset;
    unsigned int i;

    if (count == 0) {
        return 0;
    }
    asset = table->assets;
    for (i = 0; i < count; ++i, ++asset) {
        if (asset->tag == tag) {
            return asset;
        }
    }
    return 0;
}

int func_1F4AC0(Object *object)
{
    State *state = object->state;
    Asset *asset;
    Object *left, *right, *source;
    Variant *variant;
    Vec3 lo, hi;
    unsigned int flags;

    object->range_77 = 50;
    object->range_76 = 50;
    asset = FindAsset(0x5EB111E6);
    left = asset ? func_0844E0(asset, 0x2D84CEDB, object, 0xFF) : 0;
    state->left = left;
    if (!left) {
        return 0;
    }
    asset = FindAsset(0x5EB111E6);
    right = asset ? func_0844E0(asset, 0x2D84CEDB, object, 0xFF) : 0;
    state->right = right;
    if (!right) {
        left = state->left;
        func_0845F8(left, 1);
        if (left->flags & 6) {
            func_084758(left);
        }
        return 0;
    }
    state->left->range_76 = 50;
    state->left->range_77 = 50;
    state->right->range_76 = 50;
    state->right->range_77 = 50;
    func_137108(&state->left->transform.pose.position, &object->transform, &D_00276E00);
    func_137108(&state->right->transform.pose.position, &object->transform, &D_00276E10);
    func_013450(&state->segment, object, 2, 0x1C);

    source = state->segment.source;
    lo.x = state->segment.lo_offset.x + source->transform.pose.position.x;
    lo.y = state->segment.lo_offset.y + source->transform.pose.position.y;
    lo.z = state->segment.lo_offset.z + source->transform.pose.position.z;
    hi.x = state->segment.hi_offset.x + source->transform.pose.position.x;
    hi.y = state->segment.hi_offset.y + source->transform.pose.position.y;
    hi.z = state->segment.hi_offset.z + source->transform.pose.position.z;
    flags = (source->flags & 0x1420) | 1;
    variant = &source->class_info->variants[source->variant];
    if (variant->mesh) {
        flags |= 0x80;
    }
    if (variant->animation) {
        flags |= 0x100;
    }
    if (variant->collision) {
        flags |= 0x200;
    }
    state->segment.grid = state->segment.found_grid;
    if (source->class_info->special == 1) {
        flags |= 0x800;
    }
    if (source->flags & 8) {
        flags |= 0x400;
    }
    func_09D190(D_0027E978[state->segment.grid], &state->segment, &lo, &hi,
                flags | state->segment.flags);
    return 1;
}
