/* RAC5 role
 * Symbol: func_185DF8
 * Name: ElectroTorsoMessage
 * Kind: descriptive
 * Subsystem: Moby classes / EnemyElectroTorso
 * Confidence: high
 * Behavior: Message callback of the enemy. Message 4 starts the stun and
 *   sets state 3. Any other message ends a running stun, and does nothing more
 *   when the armed effect takes it. A positive amount lowers the health,
 *   scaled for a source of kind 1; at zero health the part is thrown off, the
 *   death effect is started and the enemy is removed, and 3 is returned. A
 *   negative amount heals up to 20. It then starts the hit flash and spark and
 *   returns 2.
 * Evidence: The class descriptor of EnemyElectroTorso holds this function
 *   after its update slot, and 0x89C48B8C is the key of that class.
 *   func_1CADD8 and func_1CAD10 start and end the stun, func_20EC50 receives
 *   the same arguments, and func_0845F8 removes an object. The meaning of the
 *   three middle values is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x185DF8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x185DF8 */
/* LEVEL_04.REL:0x17A738 -- damage callback of an enemy with a detachable part: takes health, dies or gets stunned. */
typedef struct Object Object;

typedef struct {
    char pad00[0x3F];
    unsigned char kind;
} Model;

typedef struct {
    float time;
    void *effect;
    void *sound;
} Stun;

typedef struct {
    char pad000[0xD4];
    Object *part;
    char pad0D8[0x14];
    Stun stun;
    unsigned char effect[0x30];
    float flash;
    float spark;
    char pad130[0x24];
    float health;
    int sprite;
} State;

typedef struct {
    int target;
} Config;

struct Object {
    char pad00[0x40];
    Model *model;
    char pad44;
    unsigned char state;
    char pad46[0xE];
    Config *config;
    State *data;
};

extern struct {
    float value;
} D_002576A8;
extern float D_00278B70[];

extern int func_1CADD8(Object *object, Stun *stun, float *settings);
extern void func_1CAD10(Object *object, Object *part, Stun *stun);
extern int func_20EC50(unsigned char *effect, unsigned char *object, float amount, int message, int value1, int value2, int value3, void *owner);
extern void func_186900(unsigned char *part);
extern void func_1FC9A8(Object *object, int target, float *data, int kind);
extern void func_0BDB90(int sprite, float size);
extern void func_0845F8(Object *object, int notify);
extern void func_220288(float *flash, void *object, unsigned char *source, int unused);
extern void func_21FCB0(float *spark, Object *object, Object *source);

static inline float Reduce(float health, float amount, Object *source)
{
    if (source->model->kind == 1) {
        return health - amount * D_002576A8.value;
    }
    return health - amount;
}

int func_185DF8(Object *object, float amount, int message, int value1, int value2, int value3, Object *source)
{
    State *data = object->data;

    if (message == 4) {
        if (func_1CADD8(object, &data->stun, D_00278B70)) {
            object->state = 3;
            return 2;
        }
        return 0;
    }
    if (object->state == 3) {
        func_1CAD10(object, data->part, &data->stun);
        object->state = 0;
    }
    if (func_20EC50(data->effect, (unsigned char *)object, amount, message, value1, value2, value3, source)) {
        return 0;
    }
    if (amount > 0.0f) {
        data->health = Reduce(data->health, amount, source);
        if (data->health <= 0.0f) {
            Config *config = object->config;

            func_186900((unsigned char *)data->part);
            data->part = 0;
            func_1FC9A8(object, config->target, (float *)data, 0x89C48B8C);
            func_0BDB90(data->sprite, 0.0f);
            func_0845F8(object, 1);
            return 3;
        }
    } else {
        data->health -= amount;
        if (data->health > 20.0f) {
            data->health = 20.0f;
        }
    }
    func_220288(&data->flash, object, (unsigned char *)source, 0);
    func_21FCB0(&data->spark, object, source);
    return 2;
}
