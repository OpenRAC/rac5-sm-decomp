/* USA LEVEL_06.REL 0x1B3138, 420-byte candidate.
 * pinned/gnu-ee-trial at -O2 -G0 linked 428 bytes with
 * 93 differing words, first at +0xC.
 * Recover the unrolled entry-zero class check and the two-record loop induction from the registration data.
 */
typedef struct {
    char pad00[0x20];
    unsigned int classId;
    char pad24[0x10];
} Model;

typedef struct {
    char pad00[4];
    Model *models;
} ModelList;

typedef struct {
    unsigned char enabled;
    unsigned char type;
} Config;

typedef struct {
    float value[6];
} Record;

typedef struct {
    struct {
        Record data;
        float pad18;
    } effect[2];
    unsigned char disabled;
} State;

typedef struct {
    char pad00[0x40];
    ModelList *modelList;
    unsigned char modelIndex;
    unsigned char pad45;
    unsigned char phase;
    char pad47[0xD];
    Config *config;
    State *state;
    char pad5C[0x1A];
    unsigned char b76;
    unsigned char b77;
} Pickup;

typedef struct {
    int category;
    float scale;
    float factor;
    unsigned int classId;
} Type;

extern const Type D_00216C88[5];
extern unsigned char D_001E506C;
extern float D_00216CE0[2], D_00216CE8[2], D_00216CF0[2], D_00216CF8[2];
extern int func_0235D0(int category, int selector);
extern void func_0E48C0(Record *record, float a, float b, float c, float d);

int func_1B3138(Pickup *pickup)
{
    Config *config = pickup->config;
    State *state = pickup->state;
    unsigned int id = pickup->modelList->models[pickup->modelIndex].classId;
    unsigned int i;
    int category;

    config->type = 0xFF;
    for (i = 0; i < 5; ++i) {
        if (D_00216C88[i].classId == id) {
            config->type = i;
            break;
        }
    }
    if (config->type >= 6)
        return 0;

    category = D_00216C88[config->type].category;
    if (D_001E506C != 0 && config->enabled != 0 && category != 0
        && func_0235D0(category, -1) == 0) {
        state->disabled = 1;
    } else {
        state->disabled = 0;
    }
    if (state->disabled != 0)
        return 0;

    pickup->phase = 0;
    pickup->b77 = 20;
    pickup->b76 = 20;
    for (i = 0; i < 2; ++i) {
        func_0E48C0(&state->effect[i].data, D_00216CE0[i], D_00216CE8[i],
                    D_00216CF0[i], D_00216CF8[i]);
    }
    return 1;
}
