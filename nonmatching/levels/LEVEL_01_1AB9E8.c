/*
 * USA LEVEL_01:0x1AB9E8. Creates a record at the input position and builds
 * its frame from the input forward direction and the owner's up axis.
 *
 * The LEVEL_01 trial emits 804 bytes for the 816-byte body and first differs
 * at +0x04. Recheck the asset-lookup setup and the live cross-product fields.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Frame;

typedef struct {
    unsigned char pad00[0x59C];
    Frame *frame;
} Owner;

typedef struct {
    Owner *owner;
    char *effect;
    unsigned char pad08[0x0C];
    unsigned int selection;
    Vec3 direction;
    unsigned char pad24[4];
    float angle0, angle1;
    unsigned short level, mode;
    unsigned char pad34[4];
    unsigned int word38, word3C;
} RecordState;

typedef struct {
    Frame frame;
    unsigned char pad40[0x18];
    RecordState *state;
} Object;

typedef struct {
    unsigned char pad00[0x24];
    unsigned int key;
    unsigned char pad28[0x1C];
} Asset;

typedef struct {
    unsigned char pad00[0x34];
    Asset *entries;
    unsigned int count;
} AssetTable;

extern AssetTable *D_00206D90;
extern const Frame D_00217DC0;
extern float D_00226E10[];
extern float sqrtf(float value);
extern Object *func_07C558(void *definition, unsigned int key, const Frame *frame, int flags);
extern char *func_16AF80(int owner, int a1, int a2, float x, float y, float z);
extern void func_1265C8(float *a, float *b, float *direction);

static __inline__ Asset *findAsset(void)
{
    const AssetTable *table = D_00206D90;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].key == 0x61BAEDB7) {
            return &table->entries[i];
        }
    }
    return 0;
}

static __inline__ void copyVector(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

Object *func_1AB9E8(Owner *owner, const Vec3 *position, const Vec3 *direction,
                    unsigned int level, unsigned int selection, int mode)
{
    Asset *asset = findAsset();
    Object *object;
    RecordState *state;
    Frame *frame;
    float squared;

    object = asset == 0 ? 0 : func_07C558(asset, 0x61BAEDB7, &D_00217DC0, 0xFF);
    if (object == 0) {
        return 0;
    }

    state = object->state;
    state->selection = selection;
    state->owner = owner;
    copyVector(&state->direction, direction);
    state->level = level;
    state->mode = mode;
    state->effect = func_16AF80((int)object, 0, (int)owner,
                               -1.0f, D_00226E10[(unsigned short)level], 0.0f);

    frame = &object->frame;
    frame->right.w = 0.0f;
    frame->up.w = 0.0f;
    frame->forward.w = 0.0f;
    frame->position.w = 1.0f;
    copyVector(&frame->forward.xyz, &state->direction);
    cross(&frame->right.xyz, &owner->frame->up.xyz, &frame->forward.xyz);
    squared = frame->right.xyz.x * frame->right.xyz.x
            + frame->right.xyz.y * frame->right.xyz.y
            + frame->right.xyz.z * frame->right.xyz.z;
    if (!(squared < 2.384185791015625e-7f)) {
        float inverse = 1.0f / sqrtf(squared);
        frame->right.xyz.x *= inverse;
        frame->right.xyz.y *= inverse;
        frame->right.xyz.z *= inverse;
    }
    cross(&frame->up.xyz, &frame->forward.xyz, &frame->right.xyz);
    copyVector(&frame->position.xyz, position);
    func_1265C8(&state->angle1, &state->angle0, &state->direction.x);
    state->word3C = 0;
    state->word38 = 0;
    return object;
}
