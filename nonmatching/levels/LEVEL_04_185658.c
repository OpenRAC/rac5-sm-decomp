/* USA LEVEL_04 0x185658, pinned with gnu-ee-trial.
 * Linked body 964/988 bytes, 231 differing words.
 * First differing word at +0x0.
 * Recover the 4-byte-aligned transform aggregate and frame lifetimes around the floorf call.
 */

/* Advances the scene trigger and its nearby particle effect. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct EmissionSettings {
    float lifetime;
    float unknown_04;
    float extra;
    char unknown_0c[8];
    unsigned int color_from;
    unsigned int color_to;
    float y_offset;
    float unknown_20;
    float lifetime_spread;
    float extra_spread;
    char unknown_2c[8];
    float y_spread;
} EmissionSettings;

typedef struct EmissionOrigin {
    Vec3 position;
    float spread;
    float unknown_10;
    float spread_range;
} EmissionOrigin;

typedef struct {
    float matrix[16];
} Mat4;

typedef struct {
    char unknown[4];
    int active_event;
    int initial_event;
    unsigned char reset_context;
    unsigned char string_index;
    short pending_bit;
} TriggerConfig;

typedef struct {
    char unknown[8];
    float accumulator;
} TriggerState;

typedef struct {
    char unknown[0xc];
    int context;
    char unknown_10[0x14];
    unsigned int id;
    char unknown_28[0x1c];
} SceneEntry;

typedef struct {
    char unknown[0x34];
    SceneEntry *entries;
    unsigned int count;
} SceneEntries;

extern int D_00234170;
extern int D_002211FC;
extern EmissionSettings D_00221218;
extern EmissionOrigin D_00221200;
extern Vec3 D_002317F8;
extern SceneEntries *D_002201B0;
extern int D_00221250[];
extern char D_0024F950[];
extern char D_00185A38[];
extern unsigned int func_0271B8(int, unsigned int);
extern void func_1FE100(int, const EmissionSettings *, const EmissionOrigin *,
                        const Vec3 *, int, float, float);
extern void func_06D5E8(void);
extern void func_04D8C8(void *, const Mat4 *);
extern void func_0BAAF0(void *);
extern char *func_13E930(int);
extern void func_0BAB98(void *, void *, void *, void *);
extern int func_08B220(int);
extern void func_026438(int, int, int, int, int, int, int);
extern float floorf(float);

static inline SceneEntry *find_scene_entry(SceneEntries *table, unsigned int id)
{
    unsigned int i;
    for (i = 0; i < table->count; ++i) {
        if (table->entries[i].id == id)
            return &table->entries[i];
    }
    return 0;
}

void func_185658(char *object)
{
    TriggerConfig *config = *(TriggerConfig **)(object + 0x54);
    TriggerState *state = *(TriggerState **)(object + 0x58);
    Vec3 *position = (Vec3 *)(object + 0x30);
    Vec3 *viewer = (Vec3 *)(D_0024F950 + 0x30);
    float dx, dy, dz;

    if (config->pending_bit != -1) {
        int index = D_00234170;
        if (index == 0x16)
            index = 3;
        else if (index == 0x17)
            index = 6;
        if (!func_0271B8(index * 2 + 2, config->pending_bit & 0xff))
            return;
        config->pending_bit = -1;
    }

    dx = position->x - viewer->x;
    dy = position->y - viewer->y;
    dz = position->z - viewer->z;
    if (dx * dx + dy * dy + dz * dz <= 1600.0f) {
        float previous;
        float next;
        float amount;
        int pool;

        D_00221200.position = *position;
        D_00221200.position.y += 0.5f;
        pool = D_002211FC;
        previous = state->accumulator;
        next = previous + 100.00000762939453125f;
        amount = floorf(next);
        if (amount > 0.0f) {
            float step = 0.009999998845160007f;
            func_1FE100(pool, &D_00221218, &D_00221200, &D_002317F8, (int)amount,
                        (1.0f - previous) * step, step);
            state->accumulator = next - amount;
        } else {
            state->accumulator = next;
        }
    }

    if (object[0x45] == 0) {
        Mat4 matrix;
        if (config->reset_context) {
            int current = *(int *)(D_0024F950 + 0x59c);
            SceneEntry *entry = find_scene_entry(D_002201B0, 0x9b5cfbd6U);
            if (current != entry->context)
                func_06D5E8();
        }
        matrix = *(Mat4 *)object;
        matrix.matrix[13] += 0.46f;
        func_04D8C8(D_0024F950, &matrix);
        object[0x45] = 1;
        func_026438(config->initial_event, 0, 0, 0, 0, -1, 1);
    } else if (object[0x45] == 1) {
        if (*(char **)(D_0024F950 + 0x334) != object) {
            object[0x46] = 1;
            return;
        }
        if (object[0x46]) {
            func_0BAAF0(0);
            object[0x46] = 0;
        }
        func_0BAB98(0, func_13E930(D_00221250[config->string_index]), 0, 0);
        if (func_08B220(2) & 0x1000)
            func_026438(config->active_event, 1, (int)D_00185A38, 0, (int)object, -1, 1);
    }
}
