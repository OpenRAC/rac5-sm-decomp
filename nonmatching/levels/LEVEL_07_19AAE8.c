/* LEVEL_07.REL [0x19AAE8, 0x19AD78). Pinned link: 644/656 bytes, first differing word +0x14.
 * Revisit preset aggregate and alignment lowering with the two 40-byte records.
 */
typedef struct {
    int count;
    float initial;
    float minimum;
    float field0C;
    float reserved10;
    float maximum;
    float radius;
    float step;
    float reserved20[2];
} Preset;

typedef struct {
    Preset first;
    Preset second;
} Presets;

typedef struct {
    unsigned char count;
    char pad01[3];
    Presets *presets;
} PresetList;

typedef struct {
    char pad00[0x0C];
    PresetList *first;
    PresetList *second;
} Definition;

typedef struct {
    char pad00[4];
    Definition *definition;
} Registration;

typedef struct {
    char pad00[0x14];
    float range_inner;
    float range_outer;
    float height;
} Effect;

typedef struct {
    char pad00[0x40];
    unsigned int flags;
} Packet;

extern Presets D_003AC630;
extern PresetList D_003AC680;
extern Presets D_003AC688;
extern PresetList D_003AC6D8;
extern Effect *D_0021D054;
extern Packet D_0021D000;
extern int D_0021D050;
extern unsigned int D_002AD6C0[];

extern int func_12D068(unsigned int id);
extern int func_1EEFE8(int context, unsigned int flags);

void func_19AAE8(Registration *registration)
{
    Effect *effect;

    registration->definition->first = &D_003AC680;
    registration->definition->first->count = 2;
    registration->definition->first->presets = &D_003AC630;

    D_003AC630.first.field0C = 0.0f;
    D_003AC630.first.step = 0.1f;
    D_003AC630.first.count = 5;
    D_003AC630.first.minimum = 1.5f;
    D_003AC630.first.maximum = 3.0f;
    D_003AC630.first.radius = 2.5f;
    D_003AC630.first.initial = 0.0f;

    D_003AC630.second = D_003AC630.first;
    D_003AC630.second.field0C = -1.0f;

    registration->definition->second = &D_003AC6D8;
    D_003AC6D8.count = 2;
    D_003AC6D8.presets = &D_003AC688;
    D_003AC688 = D_003AC630;

    effect = (Effect *)func_12D068(0x39E21E69u);
    D_0021D054 = effect;
    if (effect) {
        effect->height = 8.0f;
        D_0021D054->range_outer = 2.0f;
        D_0021D054->range_inner = 0.5f;
    }

    D_0021D000.flags = (D_002AD6C0[0x34 / 4] << 16) | 0x90003061u;
    D_0021D050 = func_1EEFE8((int)&D_0021D000,
                           (D_002AD6C0[0x78 / 4] << 16) | 0x880060C1u);
}
