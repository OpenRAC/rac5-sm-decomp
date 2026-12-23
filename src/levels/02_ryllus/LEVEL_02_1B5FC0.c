/* RAC5 role
 * Symbol: func_1B5FC0
 * Name: SetPygmyState
 * Kind: descriptive
 * Subsystem: Moby / PygmyB
 * Confidence: high
 * Behavior: Changes the state of a pygmy when the old and the new state
 *   differ. It clears the path values, starts the animation and the random
 *   timer of the new state, and stores the state in the byte at 0x45. States 8
 *   to 14 want an attack slot of the target table: the slot is requested when
 *   a target is near, otherwise the pygmy goes back to state 1, and it is
 *   given back in every other state.
 * Evidence: The update callback of PygmyB at 0x1B5C18 calls this function
 *   with the state byte and the next state. func_0835F8 starts an animation,
 *   func_1679C8 and func_167A78 take and release the entry of the table at
 *   0x64 of the variables, func_1B6550 tests whether the target entry is near,
 *   and func_08B820 returns a point of an emitter. The names of the single
 *   states are not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B5FC0; one complete USA placement
 */

/* LEVEL_02.REL:0x1B5FC0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x14];
    unsigned char unused : 1;
    unsigned char active : 1;
    char pad15[3];
} Slot;

typedef struct {
    char pad00[0x54];
    Slot *slots;
} Table;

typedef struct {
    char pad00[0x0C];
    unsigned char level;
} Rank;

typedef struct {
    char pad00[0x54];
    Rank *rank;
} Leader;

typedef struct Node {
    struct Node *next;
    char pad04[0x10];
    struct Node **previous;
} Node;

typedef struct {
    float goalX;
    float goalZ;
    int w08;
    int w0C;
    char pad10[0x0C];
    int w1C;
    int w20;
    int w24;
    char pad28[4];
    void *emitter;
    char pad30[0x30];
    Leader *leader;
    Table *table;
    char pad68;
    unsigned char slot;
    unsigned char index;
    unsigned char hidden;
} Vars;

typedef struct {
    char pad00[8];
    float speed;
    char pad0C[0xD0];
    void *callback;
} Motion;

typedef struct Moby {
    char pad00[0x45];
    unsigned char state;
    unsigned char phase;
    char pad47;
    Motion *motion;
    char pad4C[8];
    Vars *vars;
    Node *node;
    char pad5C[8];
    unsigned int flags;
    unsigned int color;
    char pad6C[4];
    float timer;
} Moby;

extern char D_0007A7C0[];

extern int rand(void);
extern float func_0834F8(Moby *moby, unsigned int animation);
extern void func_0835F8(Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_08B820(void *emitter, Vec3 *point);
extern int func_083710(Moby *moby);
extern int func_083760(Moby *moby);
extern void func_07ACB0(Moby *moby);
extern void func_07B910(Moby *moby);
extern void func_167A78(Table *table, unsigned char index);
extern int func_1B6550(Moby *moby);
extern void func_1679C8(Table *table, int index, int slot);
extern int func_1B7D68(Moby *moby);

static __inline__ int RandomInt(int low, int range)
{
    return low + rand() % range;
}

static __inline__ float RandomFloat(float low, float high)
{
    return low + rand() * 4.656612873077393e-10f * (high - low);
}

static __inline__ Slot *GetSlot(Table *table, int index)
{
    return &table->slots[index];
}

static __inline__ void Unlink(Node *node)
{
    if (node->previous) {
        *node->previous = node->next;
        if (node->next)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

void func_1B5FC0(Moby *moby, unsigned char from, unsigned char to)
{
    Vars *vars;
    int wantsSlot;
    int active;

    if (from == to)
        return;

    vars = moby->vars;
    if (from == 13)
        moby->timer = RandomInt(12, 6);
    wantsSlot = 0;
    vars->w1C = 0;
    vars->w24 = 0;
    vars->w20 = 0;
    vars->w08 = 0;
    vars->w0C = 0;

    switch (to) {
    case 0:
        func_0834F8(moby, 6);
        moby->timer = RandomInt(90, 60);
        to = 1;
        break;
    case 1:
        func_0835F8(moby, 6, 0.15f, 0, 1, 0.0f);
        moby->timer = RandomInt(90, 60);
        break;
    case 2: {
        Vec3 point;

        func_08B820(vars->emitter, &point);
        vars->goalX = point.x;
        vars->goalZ = point.z;
        moby->timer = RandomInt(90, 60);
        break;
    }
    case 3:
        moby->timer = RandomInt(45, 45);
        if (func_083710(moby) != 11)
            func_0835F8(moby, 11, 0.15f, 0, 1, 0.0f);
        break;
    case 4:
        moby->timer = RandomInt(0, 9);
        if (moby->timer > 0.0f)
            break;
        to = 5;
        /* fall through */
    case 5:
        func_0835F8(moby, 11, 0.15f, 0, 1, 0.0f);
        break;
    case 6:
        func_0835F8(moby, 7, 0.15f, 0, 1, 0.0f);
        moby->motion->speed = RandomFloat(0.5f, 1.5f);
        break;
    case 7:
        func_0835F8(moby, 9, 0.15f, 0, 1, 0.0f);
        break;
    case 8:
        wantsSlot = 1;
        func_0835F8(moby, 8, 0.15f, 0, 1, 0.0f);
        break;
    case 9:
        wantsSlot = 1;
        func_0835F8(moby, 10, 0.15f, 0, 1, 0.0f);
        break;
    case 10:
        wantsSlot = 1;
        if (func_083710(moby) != 11)
            func_0835F8(moby, 11, 0.15f, 0, 1, 0.0f);
        break;
    case 11:
        wantsSlot = 1;
        func_0835F8(moby, 10, 0.15f, 0, 1, 0.0f);
        break;
    case 12:
        wantsSlot = 1;
        if (func_083710(moby) != 11)
            func_0835F8(moby, 11, 0.15f, 0, 1, 0.0f);
        break;
    case 13:
        wantsSlot = 1;
        func_0835F8(moby, 0, 0.15f, 0, 1, 0.0f);
        break;
    case 14:
        wantsSlot = 1;
        if (!func_083760(moby))
            func_0835F8(moby, 6, 0.15f, 0, 1, 0.0f);
        break;
    case 15:
        func_0835F8(moby, 10, 0.15f, 0, 1, 0.0f);
        break;
    case 16:
        vars->hidden = 0;
        func_0835F8(moby, 4, 0.15f, 0, 1, 0.0f);
        moby->flags |= 8;
        break;
    case 17:
        moby->phase = 0;
        func_0835F8(moby, 1, 0.15f, 0, 1, 0.0f);
        moby->flags |= 8;
        Unlink(moby->node);
        break;
    case 18:
        func_0835F8(moby, 3, 0.15f, 0, 1, 0.0f);
        break;
    case 19:
        moby->flags |= 0x40;
        moby->color = 0xFFFFFFFF;
        func_07ACB0(moby);
        func_07B910(moby);
        moby->motion->callback = D_0007A7C0;
        break;
    }
    moby->state = to;

    active = GetSlot(vars->table, vars->index)->active;
    if (active && !wantsSlot) {
        func_167A78(vars->table, vars->index);
        active = 0;
        vars->slot = 0xFF;
    } else if (!active && wantsSlot) {
        if (func_1B6550(moby)) {
            active = 1;
            func_1679C8(vars->table, vars->index, vars->slot);
        } else {
            func_1B5FC0(moby, moby->state, 1);
        }
    }
    if (active && vars->slot) {
        if (vars->leader->rank->level < 2 && func_1B7D68(moby)) {
            func_167A78(vars->table, vars->index);
            vars->slot = 0;
            func_1679C8(vars->table, vars->index, 0);
        }
    }
}
