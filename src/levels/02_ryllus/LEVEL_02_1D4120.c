/* RAC5 role
 * Symbol: func_1D4120
 * Name: StoneIdolUpdate
 * Kind: descriptive
 * Subsystem: Enemy / Stone idol
 * Confidence: high
 * Behavior: Per-frame update of a stone idol. It counts a timer down and
 *   runs the current state. State 1 waits until a target is inside the trigger
 *   volume, then starts an animation and claims one of eight slots of the
 *   group; afterwards it follows its path, changes state at the end and
 *   refreshes the collision bounds. The states 2 and 3 wait until a target
 *   comes near or a time or animation ends, state 4 turns until the angle test
 *   reaches 0.9, and the states 5 to 11 wait for an animation, call their own
 *   handler or remove the object.
 * Evidence: The method table of the class StoneIdol has this body in its
 *   update slot. func_1D4568 enters a state, func_1D4908 chooses the next one,
 *   func_1D49F8 looks for a target within ten units and func_0833A0 reports
 *   the end of an animation. func_088610 and func_09BC40 compute and file the
 *   bounds. func_01AC80 writes a position that the body does not read
 *   afterwards.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D4120; one complete USA placement
 */

/* LEVEL_02.REL:0x1D4120 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int a_0C;
    int b_10;
    int c_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
    char pad_08[0x37];
    unsigned char sel_3F;
} Cfg;

typedef struct Node {
    struct Node *next_00;
    char pad_04[0xB];
    unsigned char far_0F;
    int arg_10;
    struct Node *prev_14;
} Node;

typedef struct Obj Obj;
typedef struct State State;

typedef struct {
    Obj *owner_00;
    State *state_04;
    char pad_08[8];
    float radius_10;
    char pad_14[4];
} Slot;

typedef struct {
    char pad_00[0x54];
    Slot *slots_54;
} Group;

struct State {
    char pad_00[8];
    int w_08;
    int w_0C;
    char pad_10[0x24];
    Group *group_34;
    char pad_38[4];
    void *path_3C;
    void *volume_40;
    unsigned char active_44;
    char pad_45;
    short time_46;
    unsigned char slot_48;
    unsigned char claim_49;
    char pad_4A;
    unsigned char result_4B;
};

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char state_45;
    char pad_46[0xE];
    State *info_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[8];
    float timer_70;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry D_00246BF8[];
extern char D_00240330[];
extern char D_0024033C[];

extern void func_01AC80(Vec4 *out);
extern float func_0136F0(int a0, int a1, int a2, int a3);
extern int func_031C28(State *state, Obj *o, char *name, void *path, unsigned char *result, int flags);
extern void func_082F58(Obj *o, int notify);
extern int func_0833A0(Obj *o, int a);
extern void func_0835F8(Obj *o, unsigned int index, float x, int a, int b, float y);
extern int func_088610(Vec4 *a, Vec4 *b, int c);
extern void func_09BC40(Entry *e, Node *n, Vec4 *a, Vec4 *b, unsigned int fl);
extern void func_1D4568(Obj *o, unsigned char old_state, unsigned char new_state);
extern int func_1D4908(Obj *o);
extern int func_1D49F8(Obj *o);
extern void func_1D4C30(Obj *o);
extern void func_1D4DF8(Obj *o);
extern void func_1D4E78(Obj *o);
extern int func_1D5238(Obj *o, void *volume);

static __inline__ void Unlink(Node *n)
{
    if (n->prev_14 != 0) {
        n->prev_14->next_00 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->prev_14 = n->prev_14;
        }
        n->prev_14 = 0;
    }
}

static __inline__ void Insert(Node *n, Vec4 *a, Vec4 *b, unsigned int flags, int idx)
{
    Unlink(n);
    n->far_0F = idx;
    func_09BC40(&D_00246BF8[idx], n, a, b, flags);
}

static __inline__ int IsLarge(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void UpdateBounds(Obj *o)
{
    Vec4 low;
    Vec4 high;
    Node *n;
    Rec *rec;
    unsigned int flags;
    unsigned int base;
    unsigned int alt;
    unsigned int all;
    int bit;

    rec = &o->cfg_40->recs_04[o->idx_44];
    base = o->flags_64 & 0x1420;
    alt = base | 1;
    flags = base | 0x81;
    if (rec->a_0C == 0) {
        flags = alt;
    }
    if (rec->b_10 != 0) {
        flags |= 0x100;
    }
    if (rec->c_14 != 0) {
        flags |= 0x200;
    }
    if (o->cfg_40->sel_3F == 1) {
        flags |= 0x800;
    }
    bit = (o->flags_64 >> 3) & 1;
    if (bit != 0) {
        flags |= 0x400;
    }
    all = flags | 0x10;
    n = o->node_58;
    if (func_088610(&low, &high, n->arg_10)) {
        Insert(n, &low, &high, all, IsLarge(&low, &high));
    } else {
        Unlink(n);
    }
}

/* Returns the slot that the object already holds, or takes the first free one. */
static __inline__ int Claim(Group *group, Obj *o, State *state)
{
    Slot *slots = group->slots_54;
    unsigned int i;
    unsigned int k;

    for (i = 0; i < 8; i++) {
        if (o == slots[i].owner_00)
            return i;
    }
    for (k = 0; k < 8; k++) {
        if (slots[k].owner_00 == 0) {
            slots[k].owner_00 = o;
            slots[k].state_04 = state;
            slots[k].radius_10 = 0.8f;
            return k;
        }
    }
    return 0xFF;
}

static __inline__ void SetState(Obj *o, unsigned char state)
{
    func_1D4568(o, o->state_45, state);
}

void func_1D4120(Obj *o)
{
    State *state = o->info_54;

    state->time_46--;
    switch (o->state_45) {
    case 2:
        o->timer_70 -= 1.0f;
        if (func_1D49F8(o))
            SetState(o, 4);
        else if (o->timer_70 <= 0.0f)
            SetState(o, 3);
        break;
    case 1: {
        Vec4 position;

        func_01AC80(&position);
        if (!state->active_44) {
            if (func_1D5238(o, state->volume_40)) {
                state->active_44 = 1;
                func_0835F8(o, 5, 0.15f, 0, 1, 0.0f);
                state->claim_49 = Claim(state->group_34, o, state);
            }
        } else {
            if (func_031C28(state, o, D_00240330, state->path_3C, &state->result_4B, 0x40))
                SetState(o, func_1D4908(o));
            UpdateBounds(o);
        }
        break;
    }
    case 3:
        if (func_1D49F8(o))
            SetState(o, 4);
        else if (func_0833A0(o, 0))
            SetState(o, 2);
        break;
    case 4:
        if (func_0136F0((int)o, (int)&state->w_08, (int)&state->w_0C, (int)D_0024033C) >= 0.9f)
            SetState(o, 5);
        break;
    case 5:
        if (func_0833A0(o, 0))
            SetState(o, func_1D4908(o));
        break;
    case 6:
        func_1D4C30(o);
        break;
    case 7:
        func_1D4DF8(o);
        break;
    case 8:
        if (func_0833A0(o, 0))
            SetState(o, 9);
        break;
    case 9:
        func_1D4E78(o);
        break;
    case 10:
        SetState(o, func_1D4908(o));
        break;
    case 11:
        func_082F58(o, 1);
        break;
    }
}
