/* USA LEVEL_10.REL 0x1BBA10, 200 linked bytes with pinned GNU EE and SN ld.
 * The isolated link is exact. Review the 07CB88 caller declarations before
 * integrating this body and running the complete level gate.
 */

typedef struct EffectSettings {
    unsigned char reserved[0x18];
    float duration;
} EffectSettings;

typedef struct EffectState {
    unsigned char reserved[0x40];
    EffectSettings *settings;
} EffectState;

typedef struct QuodronaObject {
    unsigned char reserved[0x58];
    EffectState *state;
    unsigned char reserved_5c[0x14];
    float time;
} QuodronaObject;

typedef struct Entry10_165480 {
    unsigned char pad_00[0x24];
    unsigned int key_24;
    unsigned char pad_28[0x44 - 0x28];
} Entry10_165480;

typedef struct Obj10_165480 {
    unsigned char pad_00[0x34];
    Entry10_165480 *entries_34;
    unsigned int count_38;
} Obj10_165480;

extern Obj10_165480 *D_0020F9F0;
extern EffectSettings D_00230FC0;
extern QuodronaObject *func_07CB88(Entry10_165480 *entry, unsigned int key,
                                  const void *transform, int alpha);

static inline Entry10_165480 *find_entry(Obj10_165480 *table, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < table->count_38; i++) {
        if (table->entries_34[i].key_24 == key)
            return &table->entries_34[i];
    }
    return 0;
}

QuodronaObject *func_1BBA10(const void *transform, EffectSettings *settings)
{
    Entry10_165480 *entry = find_entry(D_0020F9F0, 0x8ED73B6Eu);
    QuodronaObject *object;

    if (entry == 0)
        object = 0;
    else
        object = func_07CB88(entry, 0x8ED73B6Eu, transform, 0xFF);
    if (object != 0) {
        EffectState *state = object->state;
        if (settings == 0)
            settings = &D_00230FC0;
        state->settings = settings;
        object->time = settings->duration;
    }
    return object;
}
