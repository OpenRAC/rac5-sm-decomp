/*
 * USA LEVEL_01:0x16B8D0. Spawns the effect with a translated identity frame
 * and initializes its state from one of four mode-dependent presets.
 *
 * The LEVEL_01 trial links 804 of 796 bytes. The first difference is +0x04.
 * Recheck the live transform field order and the rand call's saved registers.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 axis[3];
    Vec4 position;
} Frame;

typedef struct {
    float values[3];
    int selectors[2];
    float limits[4];
} Preset;

typedef struct {
    float intensity;
    float gain;
    Preset preset;
    unsigned char pad2C[0x214];
    float scale;
    float width;
    int index;
    float amount;
    int mode;
} EffectState;

typedef struct {
    unsigned char pad00[0x45];
    unsigned char phase;
    unsigned char pad46[0x12];
    EffectState *state;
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

typedef struct {
    unsigned char pad00[0x14];
    float parameter[4];
} Sound;

typedef struct Voice Voice;

extern AssetTable *D_00206D90;
extern const Frame D_00217DC0;
extern const Preset D_00207728, D_00207750, D_00207778, D_002077A0;
extern int rand(void);
extern Object *func_07C558(void *definition, unsigned int key, Frame *transform, int flags);
extern unsigned int func_000A68(unsigned int index);
extern void func_0809D0(Object *object, int sound, Voice **handle, int loop,
                        int flags, int bit1, unsigned char priority, int bit0,
                        float a, float b, float c, float d);

static __inline__ Asset *findAsset(void)
{
    const AssetTable *table = D_00206D90;
    unsigned int i;
    for (i = 0; i < table->count; i++) {
        if (table->entries[i].key == 0xEA0FA0A2) {
            return &table->entries[i];
        }
    }
    return 0;
}

static __inline__ void copyPreset(Preset *output, const Preset *input)
{
    output->values[0] = input->values[0];
    output->values[1] = input->values[1];
    output->values[2] = input->values[2];
    output->selectors[0] = input->selectors[0];
    output->selectors[1] = input->selectors[1];
    output->limits[0] = input->limits[0];
    output->limits[1] = input->limits[1];
    output->limits[2] = input->limits[2];
    output->limits[3] = input->limits[3];
}

Object *func_16B8D0(const Vec3 *position, const Vec3 *forward, int mode, unsigned int amount)
{
    const Preset *preset;
    Frame frame;
    Asset *asset;
    Object *object;
    EffectState *state;
    const Sound *sound;
    int choiceCount = 3;

    frame.axis[0].xyz = D_00217DC0.axis[0].xyz;
    frame.axis[1].xyz = D_00217DC0.axis[1].xyz;
    frame.axis[2].xyz = D_00217DC0.axis[2].xyz;
    frame.axis[0].w = 0.0f;
    frame.axis[1].w = 0.0f;
    frame.axis[2].w = 0.0f;
    frame.position.xyz = *position;
    frame.position.w = 1.0f;

    asset = findAsset();
    object = asset != 0 ? func_07C558(asset, 0, &frame, 0xFF) : 0;
    if (object == 0) {
        return 0;
    }
    state = object->state;
    state->amount = (float)amount;
    sound = (const Sound *)func_000A68(rand() % choiceCount + 3);
    if (sound != 0) {
        func_0809D0(object, (int)sound, 0, 0, 0, 0, 0, 1,
                    sound->parameter[0], sound->parameter[1],
                    sound->parameter[2], sound->parameter[3]);
    }

    state->intensity = 0.5f;
    state->gain = 0.35f;
    state->width = 0.25f;
    state->index = 0x22;
    state->scale = 0.25f;
    state->mode = mode;

    if (mode == 0) {
        copyPreset(&state->preset, &D_00207728);
    } else {
        preset = 0;
        if (mode == 1) {
            preset = &D_00207750;
        } else if (mode == 2) {
            preset = &D_00207778;
        } else if (mode == 3) {
            preset = &D_002077A0;
        }
        if (preset != 0) {
            copyPreset(&state->preset, preset);
            state->intensity = 0.1f;
            state->scale = 0.125f;
        }
    }
    object->phase = 0;
    return object;
}
