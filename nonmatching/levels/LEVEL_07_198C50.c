/* USA LEVEL_07_198C50, 2 December 2026.
 * gnu-ee-trial links 824/852 bytes with 195 differing words from +0x38.
 * The named rand call is displaced from its retail site.
 * Reopen with a matching class-link resolution loop and asset scan layout.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;
typedef struct {
    char pad_00[0x28];
    void (*reset)(Object *object);
} ClassMethods;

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
    char pad_08[8];
    ClassMethods *methods;
    char pad_14[0x2B];
    unsigned char special;
} ClassInfo;

typedef struct {
    void *next;
    char pad_04[0xA];
    unsigned char mode;
    unsigned char grid;
    Object *source;
    void *owner_slot;
} Collision;

typedef struct {
    float rate[5];
    float phase[3];
    Collision collision;
} State;

struct Object {
    char pad_00[0x40];
    ClassInfo *class_info;
    unsigned char variant;
    char pad_45[0xF];
    unsigned int *links;
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xE];
    unsigned char range_76;
    unsigned char range_77;
};

typedef struct {
    char pad_00[0xC];
    Object *objects;
    char pad_10[0x14];
    unsigned int tag;
    char pad_28[0x1C];
} Asset;

typedef struct {
    char pad_00[0x34];
    Asset *assets;
    unsigned int count;
} AssetTable;

typedef struct {
    char data[0x68];
} Grid;

extern unsigned char *D_0021B094;
extern AssetTable *D_0021B090;
extern Object *D_0021CFE4;
extern Grid D_00244FF8[];

extern int rand(void);
extern void func_181998(char *object);
extern int func_083F28(void *lo, void *hi, void *object);
extern void func_0973F8(Grid *grid, Collision *state, Vec3 *lo, Vec3 *hi, unsigned int flags);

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

int func_198C50(Object *object)
{
    unsigned int *links = object->links;
    State *state = object->state;
    Object *linked;
    void (*reset)(Object *);
    Variant *variant;
    Vec3 lo, hi;
    unsigned int flags;
    int grid;
    int i;

    if (!ResolveLink(&links[0])) {
        return 0;
    }
    linked = (Object *)links[0];
    linked->flags |= 0x20;
    reset = linked->class_info->methods->reset;
    if (reset != 0) {
        reset(linked);
    }
    func_181998((char *)links[0]);
    for (i = 0; i < 5; ++i) {
        if (ResolveLink(&links[i + 1])) {
            linked = (Object *)links[i + 1];
            linked->flags |= 0x20;
            state->rate[i] = ((float)rand() * (1.0f / 2147483648.0f)) * 0.20000002f - 0.10000001f;
        }
    }
    if (!ResolveLink(&links[6])) {
        return 0;
    }

    state->phase[0] = 0.0f;
    state->phase[1] = 0.0f;
    state->phase[2] = 0.0f;
    state->collision.mode = 2;
    state->collision.source = object;
    state->collision.owner_slot = 0;
    state->collision.next = 0;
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
    if (func_083F28(&lo, &hi, state->collision.source)) {
        grid = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        state->collision.grid = grid;
        func_0973F8(&D_00244FF8[grid], &state->collision, &lo, &hi, flags | 0x1000);
    }

    /* The original initializer requires this asset, including on grid failure. */
    D_0021CFE4 = FindAsset(0x9FB7A6DB)->objects;
    object->range_77 = 50;
    object->range_76 = 30;
    return 1;
}
