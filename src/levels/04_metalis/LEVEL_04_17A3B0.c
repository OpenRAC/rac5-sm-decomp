/* RAC5 role
 * Symbol: func_17A3B0
 * Name: UpdateElectroTorso
 * Kind: descriptive
 * Subsystem: Moby classes / EnemyElectroTorso
 * Confidence: medium
 * Behavior: Per-frame update of the enemy. It hides or shows a linked part
 *   from one flag of the enemy and runs the shared enemy steps. In state 3 it
 *   waits for a check to pass before it returns to state 0; otherwise it
 *   lowers a delay. States 0, 1 and 4 move toward the target, state 2 stands
 *   still, and state 1 returns to 0 when the target changed, is no longer
 *   valid or the timer has run out. It then asks for the next attack and
 *   stores its id when it was started, and runs the contact and motion steps.
 * Evidence: The function is the update slot of the EnemyElectroTorso class.
 *   func_1D57E0 gives a goal position that func_177720 turns into steering,
 *   func_1E2428 returns a choice that func_1E2020 tries to start, and
 *   func_1D5C38 calls func_17AEE0 back. The meaning of the state numbers and
 *   of the linked part is inferred only.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17A3B0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17A3B0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;

typedef struct {
    int target;
} Config;

typedef struct {
    int id;
} Choice;

typedef struct {
    float speed;
    char pad004[0xD2 - 4];
    unsigned char shown;
    char padD3;
    Object *part;
    Object *target;
    int choice;
    char padE0[0xC];
    float delay;
    char padF0[8];
    char motion[0x29];
    unsigned char mode;
    char pad122[6];
    float w128;
    int w12C;
    char pad130[0x154 - 0x130];
    float distance;
} State;

struct Object {
    char pad00[0x30];
    Vec4 position;
    char pad40[5];
    unsigned char state;
    unsigned char substate;
    char pad47[0xD];
    Config *config;
    State *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

extern char D_0023A5A8[];
extern char D_002444B0[];
extern char D_002444E0[];

extern void func_1E28E0(State *data);
extern void func_1E2248(State *data, Object *object, int target, char *table, int a);
extern void func_1F4D08(float *value, int a);
extern void func_1F4930(void *value);
extern int func_1A4788(Object *object, Object *part, float *delay, char *table);
extern void func_031D58(State *data, Object *object, char *table, float x, float y);
extern void func_17AA38(Object *object);
extern int func_1D57E0(int target, Object *object, Vec4 *out, Vec4 *position);
extern void func_177720(State *data, Object *object, Vec4 *goal, char *table, int a);
extern Choice *func_1E2428(State *data, Object *object, int target, char *table, int choice);
extern int func_1E2020(State *data, Object *object, int target, char *table, int valid, Choice *choice);
extern int func_1D5BB8(int target, Object *object);
extern int func_1D5C38(int target, Object *object, void *callback, int mode);
extern void func_1E75B8(char *motion, Object *object, int target, float speed);
extern void func_17AEE0(Object *object, int mode);

static __inline__ void MoveToTarget(State *data, Object *object, Config *config, int a)
{
    Vec4 goal;

    func_1D57E0(config->target, object, &goal, &data->target->position);
    func_177720(data, object, &goal, D_002444B0, a);
}

static __inline__ int IsState2(Object *object)
{
    return object->state == 2;
}

static __inline__ int IsState2Or3(Object *object)
{
    return object->state == 2 || object->state == 3;
}

void func_17A3B0(Object *object)
{
    State *data = object->data;
    Config *config = object->config;
    Object *target;
    Choice *choice;
    int shown = ((object->flags >> 9) ^ 1) & 1;

    data->part->flags = (data->part->flags & ~0x20) | (shown << 5);
    if (shown && data->shown) {
        func_1E28E0(data);
    }
    func_1E2248(data, object, config->target, D_0023A5A8, 1);
    func_1F4D08(&data->w128, 0);
    func_1F4930(&data->w12C);
    if (object->state == 3) {
        if (func_1A4788(object, data->part, &data->delay, D_002444E0)) {
            object->state = 0;
        } else {
            func_031D58(data, object, D_002444B0, 0.0f, 0.0f);
            return;
        }
    } else {
        data->delay -= 1.0f;
    }
    target = data->target;
    if (object->state < 2) {
        func_17AA38(object);
    }
    switch (object->state) {
    case 2:
        func_031D58(data, object, D_002444B0, 0.0f, 0.0f);
        break;
    case 0:
        MoveToTarget(data, object, config, 0);
        break;
    case 1:
        MoveToTarget(data, object, config, 1);
        object->timer -= 1.0f;
        if (target != data->target || (target->flags & 6) || object->timer <= 0.0f) {
            object->state = 0;
        }
        break;
    case 4:
        MoveToTarget(data, object, config, 0);
        if ((object->substate == 0 && !IsState2(data->target)) || (object->substate == 1 && !IsState2Or3(data->target))) {
            object->state = 0;
        }
        break;
    }
    choice = func_1E2428(data, object, config->target, D_0023A5A8, data->choice);
    if (func_1E2020(data, object, config->target, D_0023A5A8, choice != 0, choice)) {
        data->choice = choice->id;
    }
    if (data->distance < 20.0f) {
        func_1D5BB8(config->target, object);
    }
    func_1D5C38(config->target, object, func_17AEE0, data->mode);
    func_1E75B8(data->motion, object, config->target, data->speed);
}
