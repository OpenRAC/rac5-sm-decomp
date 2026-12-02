/*
 * USA LEVEL_01:0x1C0B10. Emits debris at an offset from the source frame.
 * The mode can suppress the second piece.
 *
 * The LEVEL_01 trial links 676 of 812 bytes. The first difference is +0x00.
 * Establish the source-level lifetime of the copied frame and the per-piece asset-key load.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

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

typedef struct {
    unsigned char pad00[0x24];
    int word24;
} DebrisState;

typedef struct {
    unsigned char pad00[0x30];
    Vec4 position;
    unsigned char pad40[0x18];
    DebrisState *state;
} Object;

extern AssetTable *D_00206D90;
extern float D_00229268[];
extern unsigned int D_00229278[];
extern char D_002292A0[];
extern int D_002292B8[];
extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);
extern float sqrtf(float value);
extern void func_125E78(float *out, float *transform, float *source);
extern void func_0EF930(unsigned int index, float *position);
extern Object *func_07C558(void *definition, unsigned int key, int zero, int flags);
extern float func_07CEB0(void *source, void *destination, int key);
extern void func_125128(void *out, void *local, void *parent);
extern void func_1CFC20(Object *object, void *state, char *table, void *velocity, int mode);

static __inline__ Asset *findAsset(void)
{
    const AssetTable *assets = D_00206D90;
    unsigned int i;

    for (i = 0; i < assets->count; i++) {
        if (assets->entries[i].key == 0x3C9FA831) {
            return &assets->entries[i];
        }
    }
    return 0;
}

void func_1C0B10(float *frame, int mode)
{
    Vec4 center;
    unsigned int i;

    center.x = frame[12];
    center.y = frame[13];
    center.z = frame[14];
    center.w = frame[15];
    func_125E78(&center.x, frame, D_00229268);
    center.w = 1.0f;
    func_0EF930(0x16, &center.x);

    for (i = 0; i < 4; i++) {
        Asset *asset;
        Object *piece;
        Vec4 velocity;
        float angle, horizontal, squared;

        if (mode != 0 && i == 1) {
            continue;
        }
        asset = findAsset();
        piece = asset == 0 ? 0 : func_07C558(asset, D_00229278[i], 0, 0xFF);
        if (piece == 0) {
            continue;
        }
        func_07CEB0(frame, piece, D_002292B8[i]);
        func_125128(piece, piece, frame);
        velocity.x = piece->position.x - center.x;
        velocity.z = piece->position.z - center.z;
        angle = (float)rand() * 4.6566128730773926e-10f * 0.2617993950843811f
                + 0.7853981852531433f;
        horizontal = cosf(angle);
        squared = velocity.x * velocity.x + velocity.z * velocity.z;
        if (!(squared < 2.384185791015625e-7f)) {
            float factor = horizontal / sqrtf(squared);
            velocity.x = factor * velocity.x;
            velocity.z = factor * velocity.z;
        }
        velocity.y = sinf(angle);
        piece->state->word24 = 0;
        func_1CFC20(piece, piece->state, D_002292A0, &velocity, -1);
    }
}
