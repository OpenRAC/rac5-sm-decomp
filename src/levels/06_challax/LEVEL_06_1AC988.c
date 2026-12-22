/* RAC5 role
 * Symbol: func_1AC988
 * Name: ActivateRobotHead
 * Kind: descriptive
 * Subsystem: Enemies / Robot head
 * Confidence: medium
 * Behavior: Prepares a robot head for use. It sets a draw field and flag
 *   0x1000, returns 1 at once in mode 2, runs the shared set-up and returns 0
 *   when that fails or the configuration has no path or parent. With a carried
 *   object it stores the index of the table entry whose key equals the class
 *   key of that object, without one it returns 0 in mode 5. Finally it reads
 *   the health from the per-level tuning table, sets the hit timer to 1.5 and
 *   returns 1.
 * Evidence: The body is TMRobotHeadC::activate in the class table. The
 *   damage handler LEVEL_06_1ACAE0 uses 0x54 as health, compares 0x58 with 1.5
 *   and indexes the same table D_00216498 with the byte at 0x60. D_00209670
 *   minus 1 and func_026840 select the table row. The names path and carried
 *   are readings of the null tests, not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1AC988; one complete USA placement
 */

/* LEVEL_06.REL:0x1AC988 */
typedef struct Class {
    char pad00[0x24];
    unsigned int key;
} Class;

typedef struct Carried {
    char pad00[0x40];
    Class *cls;
} Carried;

typedef struct Config {
    void *parent;
    char pad04[0x2C];
    Carried *carried;
    char pad34[4];
    void *path;
} Config;

typedef struct State {
    char pad00[0x54];
    float health;
    float hit_timer;
    char pad5C[4];
    unsigned char variant;
} State;

typedef struct Object {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    Config *config;
    State *state;
    char pad5C[8];
    int flags;
    char pad68[0x10];
    unsigned int draw_flags;
} Object;

typedef struct Variant {
    char pad00[0x14];
    unsigned int key;
    char pad18[4];
} Variant;

typedef struct Tuning {
    float values[4][4][4];
} Tuning;

extern Variant D_00216498[2];
extern Tuning D_00208C80;
extern int D_00209670;

extern int func_026840(void);
extern int func_1B0520(Object *object);

static inline float GetTuning(int column)
{
    return D_00208C80.values[D_00209670 - 1][func_026840()][column];
}

int func_1AC988(Object *object)
{
    Config *config;
    State *state;

    object->draw_flags = (object->draw_flags & 0xFFF0FFFF) | 0x20000;
    object->flags |= 0x1000;
    if (object->mode == 2)
        return 1;
    config = object->config;
    state = object->state;
    if (!func_1B0520(object))
        return 0;
    if (config->path == 0)
        return 0;
    if (config->parent == 0)
        return 0;
    if (config->carried != 0) {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            if (D_00216498[i].key == config->carried->cls->key) {
                state->variant = i;
                break;
            }
        }
    } else if (object->mode == 5) {
        return 0;
    }
    state->health = GetTuning(0);
    state->hit_timer = 1.5f;
    return 1;
}
