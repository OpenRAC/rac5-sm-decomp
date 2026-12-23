/* RAC5 role
 * Symbol: func_188230
 * Name: ChooseSawTorsoTarget
 * Kind: descriptive
 * Subsystem: AI / Targeting
 * Confidence: high
 * Behavior: Chooses the target of the enemy: first an entity within 30
 *   degrees of its facing, then one at any angle. Without a target the enemy
 *   goes to state 2. With a target it looks for a goal object on the way and,
 *   when there is one, makes it the target, goes to state 4 and stores in the
 *   substate which of the two searches found it.
 * Evidence: func_1FA3F0 selects a target by distance and cosine range,
 *   func_1FB338 and func_1FB028 return an object or zero, and the update of
 *   EnemySawTorso (LEVEL_04:0x17C4E8) calls this function in state 0. It has
 *   the same steps as LEVEL_04:0x17AA38 of the electro torso.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x188230; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x188230 */
/* LEVEL_04.REL:0x17CB40 -- chooses the enemy's target, first in front, then at any angle, and picks a goal object on the way to it. */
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
    char pad_00[0xB8];
    Object *target;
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
};

extern float D_00277980[];
extern Slot *func_1FA3F0(Owner *owner, Object *self, Vec3 *position, float *distance, Object *ignored, float min_squared, float max_squared, float min_cos, float max_cos);
extern int func_1FB338(void *owner, void *position, void *current, void *target, float reach);
extern int func_1FB028(void *owner, float *position, char *current, char *target, float *limits);

static inline Object *FindTarget(Object *object, Config *config, float min_cos, float max_cos)
{
    Slot *slot = func_1FA3F0(config->targets, object, &object->position, 0, 0, 0.0f, 1.0e30f, min_cos, max_cos);

    return slot ? slot->entity : 0;
}

void func_188230(Object *object)
{
    Config *config = object->config;
    State *data = object->data;
    Object *previous = data->target;
    Object *goal;

    data->target = FindTarget(object, config, 0.8660254f, 1.0001f);
    if (!data->target) {
        data->target = FindTarget(object, config, -1.0f, 1.0001f);
        if (!data->target) {
            object->state = 2;
            return;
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
