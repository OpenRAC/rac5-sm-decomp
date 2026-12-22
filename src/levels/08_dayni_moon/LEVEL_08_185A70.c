/* RAC5 role
 * Symbol: func_185A70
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
 *   func_1FA760 gives a goal position that func_182F10 turns into steering,
 *   func_209A00 returns a choice that func_2095F8 tries to start, and
 *   func_1FABB8 calls func_1865A0 back. The meaning of the state numbers and
 *   of the linked part is inferred only.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x185A70; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x185A70 */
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

extern char D_0026BAB8[];
extern char D_00278B40[];
extern char D_00278B70[];

extern void func_209EB8(State *data);
extern void func_209820(State *data, Object *object, int target, char *table, int a);
extern void func_220310(float *value, int a);
extern void func_21FF38(void *value);
extern int func_1CB070(Object *object, Object *part, float *delay, char *table);
extern void func_034FD0(State *data, Object *object, char *table, float x, float y);
extern void func_1860F8(Object *object);
extern int func_1FA760(int target, Object *object, Vec4 *out, Vec4 *position);
extern void func_182F10(State *data, Object *object, Vec4 *goal, char *table, int a);
extern Choice *func_209A00(State *data, Object *object, int target, char *table, int choice);
extern int func_2095F8(State *data, Object *object, int target, char *table, int valid, Choice *choice);
extern int func_1FAB38(int target, Object *object);
extern int func_1FABB8(int target, Object *object, void *callback, int mode);
extern void func_20F188(char *motion, Object *object, int target, float speed);
extern void func_1865A0(Object *object, int mode);

static __inline__ void MoveToTarget(State *data, Object *object, Config *config, int a)
{
    Vec4 goal;

    func_1FA760(config->target, object, &goal, &data->target->position);
    func_182F10(data, object, &goal, D_00278B40, a);
}

static __inline__ int IsState2(Object *object)
{
    return object->state == 2;
}

static __inline__ int IsState2Or3(Object *object)
{
    return object->state == 2 || object->state == 3;
}

void func_185A70(Object *object)
{
    State *data = object->data;
    Config *config = object->config;
    Object *target;
    Choice *choice;
    int shown = ((object->flags >> 9) ^ 1) & 1;

    data->part->flags = (data->part->flags & ~0x20) | (shown << 5);
    if (shown && data->shown) {
        func_209EB8(data);
    }
    func_209820(data, object, config->target, D_0026BAB8, 1);
    func_220310(&data->w128, 0);
    func_21FF38(&data->w12C);
    if (object->state == 3) {
        if (func_1CB070(object, data->part, &data->delay, D_00278B70)) {
            object->state = 0;
        } else {
            func_034FD0(data, object, D_00278B40, 0.0f, 0.0f);
            return;
        }
    } else {
        data->delay -= 1.0f;
    }
    target = data->target;
    if (object->state < 2) {
        func_1860F8(object);
    }
    switch (object->state) {
    case 2:
        func_034FD0(data, object, D_00278B40, 0.0f, 0.0f);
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
    choice = func_209A00(data, object, config->target, D_0026BAB8, data->choice);
    if (func_2095F8(data, object, config->target, D_0026BAB8, choice != 0, choice)) {
        data->choice = choice->id;
    }
    if (data->distance < 20.0f) {
        func_1FAB38(config->target, object);
    }
    func_1FABB8(config->target, object, func_1865A0, data->mode);
    func_20F188(data->motion, object, config->target, data->speed);
}
