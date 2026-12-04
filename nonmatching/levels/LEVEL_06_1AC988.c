/* USA LEVEL_06.REL 0x1AC988, 344 bytes.
 * Measured with pinned/gnu-ee-trial (-O2 -G0).
 * 344/344 bytes, 57 differing words, first word +0x8.
 * Recover the table-search first-iteration split and the draw-flag and allocation live ranges.
 */
typedef struct Obj Obj;

typedef struct {
    char pad00[0x24];
    unsigned int key;
} Model;

typedef struct {
    char pad00[0x40];
    Model *model;
} Effect;

typedef struct {
    Obj *parent;
    char pad04[0x2C];
    Effect *effect;
    char pad34[4];
    void *required;
} Config;

typedef struct {
    char pad00[0x54];
    float hp;
    float timer;
    char pad5C[4];
    unsigned char variant;
} State;

struct Obj {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    Config *config;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x10];
    unsigned int draw;
};

typedef struct {
    char pad00[0x14];
    unsigned int key;
    char pad18[4];
} Variant;

extern const Variant D_216498[2];
extern const float D_208C80[];
extern int D_209670;
extern int func_026840(void);
extern int func_1B0520(Obj *obj);

int func_1AC988(Obj *obj)
{
    Config *config;
    State *state;
    Effect *effect;
    unsigned int i;
    int index;

    obj->draw = (obj->draw & 0xFFF0FFFFU) | 0x20000U;
    obj->flags |= 0x1000U;
    if (obj->mode == 2)
        return 1;

    config = obj->config;
    state = obj->state;
    if (!func_1B0520(obj) || !config->required || !config->parent)
        return 0;
    effect = config->effect;
    if (effect) {
        for (i = 0; i < 2; ++i) {
            if (D_216498[i].key == effect->model->key) {
                state->variant = i;
                break;
            }
        }
    }

    if (obj->mode == 5)
        return 0;
    index = func_026840();
    state->timer = 1.5f;
    state->hp = D_208C80[index * 4 + (D_209670 - 1) * 16];
    return 1;
}
