/* RAC5 role
 * Symbol: func_1860F8
 * Name: ChooseEnemyTarget
 * Kind: descriptive
 * Subsystem: Moby classes / EnemyElectroTorso
 * Confidence: high
 * Behavior: Chooses the target of the enemy. It first looks for one in front
 *   and between 3.5 and 10 units away, then at any angle beyond 3.5 units,
 *   then at any distance; without a result it falls back to the previously
 *   ignored object. In the last two cases it starts state 1 for thirty frames,
 *   or state 2 when there is no target at all. It then may replace the target
 *   with a goal object on the way and enter state 4.
 * Evidence: func_1FA3F0 selects a target by squared distance and by the
 *   cosine to the facing, func_1FB338 and func_1FB028 return a goal object
 *   from the previous and the new target, and the class update of
 *   EnemyElectroTorso calls this body in states 0 and 1. The substate at 0x46
 *   tells which of the two found the goal.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1860F8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1860F8 */
typedef struct Object Object;
typedef struct Owner Owner;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Slot {
    Object *entity;
    int data;
} Slot;

typedef struct Config {
    Owner *targets;
} Config;

typedef struct State {
    char pad_00[0xD8];
    Object *target;
    Object *ignored;
    char pad_E0[0x154 - 0xE0];
    float distance;
} State;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[9];
    unsigned char state;
    unsigned char substate;
    char pad_47[0xD];
    Config *config;
    State *data;
    char pad_5C[0x14];
    float timer;
};

extern float D_00277980[];
extern Slot *func_1FA3F0(Owner *owner, Object *self, Vec3 *position, float *distance, float min_squared, float max_squared, float min_cos, float max_cos, Object *ignored);
extern int func_1FB338(void *owner, void *position, void *current, void *target, float reach);
extern int func_1FB028(void *owner, float *position, char *current, char *target, float *limits);

static inline Object *FindTarget(Object *object, State *data, Config *config, float min_squared, float max_squared, float min_cos, float max_cos)
{
    Slot *slot = func_1FA3F0(config->targets, object, &object->position, 0, min_squared, max_squared, min_cos, max_cos, data->ignored);

    return slot ? slot->entity : 0;
}

void func_1860F8(Object *object)
{
    State *data = object->data;
    Config *config = object->config;
    Object *previous = data->target;
    Object *goal;

    data->target = FindTarget(object, data, config, 12.25f, 100.0f, 0.8660254f, 1.0001f);
    if (!data->target) {
        data->target = FindTarget(object, data, config, 12.25f, 1.0e30f, -1.0001f, 1.0001f);
        if (!data->target) {
            data->target = FindTarget(object, data, config, 0.0f, 1.0e30f, -1.0001f, 1.0001f);
            if (!data->target) {
                data->target = data->ignored;
                data->ignored = 0;
            }
            object->state = 1;
            object->timer = 30.0f;
            if (!data->target) {
                object->state = 2;
                return;
            }
        }
    }
    goal = (Object *)func_1FB338(config->targets, &object->position, previous, data->target, data->distance / 20.0f);
    if (goal) {
        data->target = goal;
        object->state = 4;
        object->substate = 1;
    } else {
        goal = (Object *)func_1FB028(config->targets, &object->position.x, (char *)previous, (char *)data->target, D_00277980);
        if (goal) {
            data->target = goal;
            object->state = 4;
            object->substate = 0;
        }
    }
}
