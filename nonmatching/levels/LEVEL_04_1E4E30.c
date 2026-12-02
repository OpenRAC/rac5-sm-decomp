/* USA LEVEL_04.REL body at 0x1E4E30. Retained C reconstruction.
 * Linked using the pinned compiler route and GNU EE as.
 * 664 of 704 bytes, 169 differing words.
 * First differing word at +0x8 in the representative placement.
 * Recover effect-table element types and the ordering of the two joint passes.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float level;
    char unknown_04[0x14];
    unsigned int firstHandles[8];
    unsigned int secondHandles[8];
    char unknown_58[0x32];
    unsigned char upper;
    unsigned char unknown_8b;
    unsigned char mode;
} State;

typedef struct {
    char unknown_00[0x20];
    Vec3 forward;
    char unknown_2c[0x2C];
    State *state;
} Object;

typedef struct {
    char unknown_00[8];
    float height;
} Threshold;

typedef struct {
    char unknown_00[4];
    const Threshold *threshold;
} Settings;

typedef struct {
    char unknown_00[0x2C];
    unsigned int count;
    char unknown_30[8];
} EffectConfig;

typedef struct {
    int xw;
    float y;
    int zw;
} Shot;

typedef struct {
    Shot parameters;
    char unknown_0c[4];
} ShotConfig;

extern int D_00244848[2];
extern int D_00244850[2];
extern ShotConfig D_002448A0[4];
extern EffectConfig D_002448E0[4];
extern void func_1E50F0(Object *object);
extern void func_0804F8(void *object, float *out, int joint);
extern void func_1E5348(char *object, int point, Shot *shot);
extern void func_1E5550(Object *object, const Vec3 *near, unsigned int *handles,
                       const EffectConfig *config, int changed);

static __inline__ void Offset(Vec3 *out, const Vec3 *point, const Vec3 *forward, float scale)
{
    out->x = point->x + forward->x * scale;
    out->y = point->y + forward->y * scale;
    out->z = point->z + forward->z * scale;
}

void func_1E4E30(Object *object, const Settings *settings, float cutoff, float height)
{
    State *state = object->state;
    unsigned int mode;
    unsigned int index;
    EffectConfig *config;
    ShotConfig *shot;
    int changed;
    float level = state->level;

    if (state->upper) {
        mode = 4;
    } else if (level < settings->threshold->height) {
        mode = 1;
    } else if (level < cutoff) {
        mode = 2;
    } else {
        mode = 3;
    }
    changed = mode != state->mode;
    if (changed && state->mode != 0)
        func_1E50F0(object);

    config = &D_002448E0[mode - 1];
    shot = &D_002448A0[mode - 1];
    for (index = 0; index < 2; ++index) {
        Vec3 near;
        Vec3 offset;
        func_0804F8(object, &near.x, D_00244848[index]);
        Offset(&offset, &near, &object->forward, -0.025f);
        func_1E5348((char *)object, (int)&offset, &shot->parameters);
        func_1E5550(object, &near, &state->firstHandles[index * config->count], config, changed);
    }

    if (state->upper) {
        for (index = 0; index < 2; ++index) {
            Vec3 near;
            Vec3 offset;
            func_0804F8(object, &near.x, D_00244850[index]);
            Offset(&offset, &near, &object->forward, -0.05f);
            func_1E5348((char *)object, (int)&offset, &shot->parameters);
            func_1E5550(object, &near, &state->secondHandles[index * config->count], config, changed);
        }
    }
    state->mode = mode;
}
