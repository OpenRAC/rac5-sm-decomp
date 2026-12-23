/* RAC5 role
 * Symbol: func_165CA0
 * Name: EliteCloneSpeedy_SetState
 * Kind: descriptive
 * Subsystem: Enemies / EliteCloneSpeedy
 * Confidence: medium
 * Behavior: Leaves the state in the byte at 0x45 and enters the requested
 *   one. Leaving state 0 runs func_165A20, leaving state 4 stops the voice and
 *   sets a 60 frame value, leaving state 8 clears a word of the variables.
 *   Entering a state starts its animation; state 1 also picks a point 10 units
 *   ahead as target, state 4 plays a sound, state 9 picks a point 5 units
 *   behind, state 11 enters the object into the collision grid again, and
 *   state 12 starts an effect and removes the object.
 * Evidence: The routine lies between the EliteCloneSpeedy callbacks of the
 *   class callback table and is called by the update helpers at 0x165748,
 *   0x1673D0 and 0x167540 with a state number. func_07D358 and func_07D188
 *   start animations, func_0955E0 and func_095BC8 enter and leave a grid slot
 *   of D_00238AF8, and func_081000 plays the sound D_00210414. The meaning of
 *   the single states is inferred from these calls.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x165CA0; one complete USA placement
 */

/* LEVEL_10.REL:0x165CA0 */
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

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

struct Moby;

typedef struct {
    float targetX;
    float targetZ;
    char pad08[0x14];
    int slot;
} Vars;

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
    char pad24[0x54];
    void *voice;
    Vec3 goal;
    char pad88[0x7C];
    float chargeTime;
    float dodgeTime;
    char pad10C[9];
    unsigned char fired;
    unsigned char charging;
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
    Vars *vars;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float rate;
} Moby;

extern GridSlot D_00238AF8[];
extern Sound *D_00210414;
extern char *D_001FCFAC;

extern void func_165A20(Moby *moby);
extern void func_081168(void *voice);
extern int func_030D70(Vars *vars, Vec3 *position, int flag);
extern void func_07D358(Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_07D188(Moby *moby, float start, unsigned int animation);
extern void func_081000(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, unsigned char priority, int c,
                        float volume, float pitch, float near, float far);
extern void func_095BC8(GridSlot *slot, unsigned int index);
extern void func_0955E0(GridSlot *slot, State *node, Vec3 *low, Vec3 *high, unsigned int flags);
extern void func_1E0240(Moby *moby, int effect, int c, float scale);
extern void func_0745B8(Moby *moby);

static __inline__ void Vec3_Copy(Vec3 *r, const Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static __inline__ void Vec3_Add(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

static __inline__ void Vec3_AddScaled(Vec3 *r, const Vec3 *a, const Vec3 *b, float s)
{
    r->x = a->x + b->x * s;
    r->y = a->y + b->y * s;
    r->z = a->z + b->z * s;
}

static __inline__ void SetTarget(Vars *vars, float x, float z)
{
    vars->targetX = x;
    vars->targetZ = z;
}

static __inline__ void PlaySound(Moby *moby, Sound *sound, void **handle, int loop, int priority)
{
    if (sound)
        func_081000(moby, sound, handle, loop, 0, 0, priority, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void ReleaseGrid(GridSlot *slot, unsigned short *id)
{
    if (*id != 0xFFFF) {
        func_095BC8(slot, *id);
        *id = 0xFFFF;
    }
}

static __inline__ void UpdateGrid(State *node, Vec3 *low, Vec3 *high)
{
    Moby *target;
    Shape *shape;
    unsigned int flags;
    unsigned int alt;
    unsigned int bits;
    unsigned int allBits;
    unsigned int grid;

    target = node->target;
    Vec3_Add(low, &node->low, &target->pos);
    Vec3_Add(high, &node->high, &target->pos);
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
    if (((target->flags >> 3) & 1) != 0)
        bits |= 0x400;
    allBits = bits | node->bits;
    grid = node->nextGrid;
    ReleaseGrid(&D_00238AF8[node->grid], &node->id);
    node->grid = grid;
    func_0955E0(&D_00238AF8[grid], node, low, high, allBits);
}

void func_165CA0(Moby *moby, unsigned char mode)
{
    Vars *vars = moby->vars;
    State *state = moby->state;
    Vec3 start;
    Vec3 end;

    switch (moby->mode) {
    case 0:
        func_165A20(moby);
        break;
    case 4:
        func_081168(state->voice);
        state->charging = 0;
        state->chargeTime = 60.0f;
        break;
    case 8:
        vars->slot = 0;
        break;
    }

    switch (mode) {
    case 1:
        Vec3_Copy(&start, &moby->pos);
        Vec3_AddScaled(&start, &start, &moby->forward, 10.0f);
        func_030D70(vars, &start, 0);
        SetTarget(vars, start.x, start.z);
        moby->rate = 45.0f;
        func_07D358(moby, 1, 0.15f, 0, 1, 0.0f);
        break;
    case 2:
        func_07D358(moby, 0, 0.15f, 0, 1, 0.0f);
        break;
    case 3:
        func_07D358(moby, 5, 0.15f, 0, 1, 0.0f);
        break;
    case 4:
        PlaySound(moby, D_00210414, &state->voice, 0, 0);
        moby->rate = 90.0f;
        state->fired = 0;
        func_07D188(moby, 0.0f, 6);
        break;
    case 5:
        func_07D358(moby, 7, 0.15f, 0, 1, 0.0f);
        break;
    case 7:
        func_07D358(moby, 2, 0.15f, 0, 1, 0.0f);
        break;
    case 6:
        func_07D358(moby, 2, 0.15f, 0, 1, 0.0f);
        break;
    case 8:
        func_07D358(moby, 9, 0.15f, 0, 1, 0.0f);
        break;
    case 9:
        Vec3_Copy(&start, &moby->forward);
        Vec3_AddScaled(&end, &moby->pos, &start, -5.0f);
        func_030D70(vars, &end, 0);
        Vec3_Copy(&state->goal, &end);
        func_07D188(moby, 0.0f, 3);
        state->dodgeTime = 90.0f;
        break;
    case 10:
        func_07D188(moby, 0.0f, 8);
        break;
    case 11:
        moby->flags |= 0x408;
        func_07D188(moby, 0.0f, 4);
        UpdateGrid(state, &start, &end);
        break;
    case 12:
        func_1E0240(moby, *(int *)(D_001FCFAC + 0x13738), 0x15, 0.2f);
        func_0745B8(moby);
        break;
    }

    moby->mode = mode;
}
