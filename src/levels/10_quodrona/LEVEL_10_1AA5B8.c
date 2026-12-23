/* RAC5 role
 * Symbol: func_1AA5B8
 * Name: RatchetCloneWrench_Update
 * Kind: descriptive
 * Subsystem: Enemies / RatchetCloneWrench
 * Confidence: high
 * Behavior: Per-frame update of the wrench clone. Copies the visibility bit
 *   to the wrench object, counts a cooldown byte down and runs the handler of
 *   the state in the byte at 0x45. Attack states tell the wrench to act once
 *   the animation time passes a limit, states that wait for the end of an
 *   animation ask func_1AAE68 for the next state, and the moving states 17, 20
 *   and 23 also enter the collision node of the clone again.
 * Evidence: The class callback table names this function as the update slot
 *   of RatchetCloneWrench. func_1AAB68 changes the state, func_07D0E8 reports
 *   the end of the animation, func_07D0C0 returns the animation time,
 *   func_1CE0B8 and func_1CE0F0 act on the object at 0x6C of the state record,
 *   and func_0955E0 enters a node into the grid table D_00238AF8. The meaning
 *   of each state number is inferred from the handlers.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1AA5B8; one complete USA placement
 */

/* LEVEL_10.REL:0x1AA5B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x68];
} GridSlot;

typedef struct {
    char pad00[0x0C];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Shape;

typedef struct {
    char pad00[4];
    Shape *shapes;
    char pad08[0x37];
    unsigned char kind;
} Model;

struct Moby;

typedef struct {
    unsigned short id;
    char pad02;
    unsigned char grid;
    struct Moby *target;
    Vec3 low;
    Vec3 high;
    unsigned char nextGrid;
    char pad21;
    unsigned short bits;
} GridNode;

typedef struct {
    char pad00[4];
    GridNode node;
    char pad28[0x40];
    unsigned char cooldown;
    char pad69[3];
    struct Moby *wrench;
    int wait;
} State;

typedef struct Moby {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 pos;
    char pad3C[4];
    Model *model;
    unsigned char shape;
    unsigned char mode;
    char pad46[0xE];
    void *vars;
    State *state;
    char pad5C[8];
    int flags;
    int color;
} Moby;

extern GridSlot D_00238AF8[];
extern float D_0022F750[];

extern void func_1E2060(Moby *moby);
extern int func_1E2ED0(Moby *moby);
extern void func_1E20A0(Moby *moby);
extern void func_1E2460(Moby *moby);
extern void func_1E2288(Moby *moby);
extern int func_07D0E8(Moby *moby, int flag);
extern void func_1E26D0(Moby *moby, int state);
extern int func_1AAE68(Moby *moby);
extern void func_1AAB68(Moby *moby, int state);
extern int func_030DF8(void *vars, Moby *moby, float *tuning, unsigned int flags);
extern int func_030F98(float facing, void *vars, Moby *moby, float *tuning, int animation);
extern float func_07D0C0(Moby *moby);
extern void func_1CE0B8(Moby *wrench, Vec3 *direction);
extern void func_1CE0F0(Moby *wrench);
extern void func_1E1C70(Moby *moby);
extern void func_1E1D10(Moby *moby);
extern void func_1E2038(Moby *moby);
extern void func_095BC8(GridSlot *slot, unsigned int index);
extern void func_0955E0(GridSlot *slot, GridNode *node, Vec3 *low, Vec3 *high, unsigned int flags);

static __inline__ void Vec3_Add(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

static __inline__ void ReleaseGrid(GridSlot *slot, unsigned short *id)
{
    if (*id != 0xFFFF) {
        func_095BC8(slot, *id);
        *id = 0xFFFF;
    }
}

static __inline__ void UpdateGrid(GridNode *node)
{
    Vec3 low;
    Vec3 high;
    Moby *target;
    Shape *shape;
    unsigned int flags;
    unsigned int alt;
    unsigned int bits;
    unsigned int allBits;
    unsigned int grid;

    target = node->target;
    Vec3_Add(&low, &node->low, &target->pos);
    Vec3_Add(&high, &node->high, &target->pos);
    flags = target->flags & 0x1420;
    shape = target->model->shapes + target->shape;
    alt = flags | 1;
    bits = flags | 0x81;
    if (shape->w0C == 0)
        bits = alt;
    if (shape->w10 != 0)
        bits |= 0x100;
    if (shape->w14 != 0)
        bits |= 0x200;
    if (target->model->kind == 1)
        bits |= 0x800;
    if ((((unsigned int)target->flags >> 3) & 1) != 0)
        bits |= 0x400;
    allBits = bits | node->bits;
    grid = node->nextGrid;
    ReleaseGrid(&D_00238AF8[node->grid], &node->id);
    node->grid = grid;
    func_0955E0(&D_00238AF8[grid], node, &low, &high, allBits);
}

static __inline__ unsigned char IsMode(Moby *moby, int mode)
{
    return moby->mode == mode;
}

static __inline__ void SetHidden(Moby *moby, int hidden)
{
    moby->flags = (moby->flags & ~0x20) | (hidden << 5);
}

static __inline__ void CoolDown(Moby *moby)
{
    State *state = moby->state;

    if (state->cooldown)
        state->cooldown--;
}

void func_1AA5B8(Moby *moby)
{
    State *state = moby->state;
    void *vars = moby->vars;

    SetHidden(state->wrench, (moby->flags & 0x200) == 0);
    CoolDown(moby);

    switch (moby->mode) {
    case 2:
        func_1E2060(moby);
        break;
    case 10:
        if (func_1E2ED0(moby))
            func_1AAB68(moby, func_1AAE68(moby));
        break;
    case 11:
        func_1E20A0(moby);
        break;
    case 12:
        func_1E2460(moby);
        break;
    case 13:
        func_1E2288(moby);
        break;
    case 15:
        if (func_07D0E8(moby, 0))
            func_1E26D0(moby, 9);
        break;
    case 17: {
        int next = func_1AAE68(moby);

        if (next != 17)
            func_1AAB68(moby, next);
        else if (func_030DF8(vars, moby, D_0022F750, 0))
            func_1AAB68(moby, 23);
        UpdateGrid(&state->node);
        break;
    }
    case 18:
        if (func_07D0C0(moby) >= 1.2333333f && !IsMode(state->wrench, 1)) {
            func_1CE0B8(state->wrench, &moby->forward);
            func_1AAB68(moby, 19);
        }
        break;
    case 19:
        if (func_07D0E8(moby, 0))
            func_1AAB68(moby, func_1AAE68(moby));
        break;
    case 20: {
        int next = func_1AAE68(moby);

        if (next != 20)
            func_1AAB68(moby, next);
        else if (func_030DF8(vars, moby, D_0022F750, 0))
            func_1AAB68(moby, 23);
        UpdateGrid(&state->node);
        break;
    }
    case 21:
        if (!IsMode(state->wrench, 2) && func_07D0C0(moby) >= 0.4f)
            func_1CE0F0(state->wrench);
        if (func_07D0E8(moby, 0))
            func_1AAB68(moby, func_1AAE68(moby));
        break;
    case 23: {
        int next = func_1AAE68(moby);

        if ((next != 17 && next != 20) || func_030F98(0.9f, vars, moby, D_0022F750, 4))
            func_1AAB68(moby, next);
        UpdateGrid(&state->node);
        break;
    }
    case 7:
        func_1E1C70(moby);
        break;
    case 8:
        func_1E1D10(moby);
        break;
    case 9:
        func_1E2038(moby);
        if (!(moby->flags & 6)) {
            state->wrench->color = moby->color;
            state->wrench->flags = (state->wrench->flags & ~0x40) | (moby->flags & 0x40);
        }
        break;
    case 24:
        if (!IsMode(state->wrench, 2) && func_07D0C0(moby) >= 0.4f)
            func_1CE0F0(state->wrench);
        /* fall through */
    case 26:
        if (func_07D0E8(moby, 0)) {
            if (func_1E2ED0(moby))
                func_1AAB68(moby, func_1AAE68(moby));
            else
                func_1AAB68(moby, 25);
        }
        break;
    case 25:
        if (func_1E2ED0(moby))
            func_1AAB68(moby, func_1AAE68(moby));
        else if (--state->wait <= 0)
            func_1AAB68(moby, 24);
        break;
    }
}
