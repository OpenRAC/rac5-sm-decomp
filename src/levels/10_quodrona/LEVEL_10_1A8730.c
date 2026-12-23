/* RAC5 role
 * Symbol: func_1A8730
 * Name: RatchetCloneBlaster_Update
 * Kind: descriptive
 * Subsystem: Enemies / RatchetCloneBlaster
 * Confidence: high
 * Behavior: Per-frame update of the blaster clone. Copies the visibility bit
 *   to the blaster object, lowers a timer and three counters and runs the
 *   handler of the state in the byte at 0x45. State 20 walks to the player or
 *   starts a shot, states 19 and 24 fire once when the animation time passes a
 *   limit, state 23 turns to the target object and shoots when the way from
 *   the muzzle to it is free, and state 10 waits for the player to move before
 *   the next state is chosen.
 * Evidence: The class callback list names this address
 *   RatchetCloneBlaster::update, and it shares its handlers with the update of
 *   RatchetCloneWrench (LEVEL_10:0x1AA5B8). func_1A8E40 enters a state and
 *   func_1A93C0 chooses the next one, func_145CD8 fires at a point, and
 *   func_026618 tests the line while flag 8 is set on the grid entries of the
 *   clone and the target in D_00238AF8. The purpose of the counters at 0x7C
 *   and 0x7F is not fully known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A8730; one complete USA placement
 */

/* LEVEL_10.REL:0x1A8730 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
} GridEntry;

typedef struct {
    char pad00[0x64];
    GridEntry *entries;
} GridSlot;

typedef struct {
    unsigned short id;
    char pad02;
    unsigned char grid;
} GridNode;

typedef struct Moby Moby;

typedef struct {
    Vec2 destination;
    float turn;
    float turn_rate;
    char pad10[0x2C];
    Moby *target;
} Walker;

typedef struct {
    char pad00[4];
    GridNode node;
    char pad08[0x60];
    unsigned char cooldown;
    char pad69[3];
    Moby *blaster;
    Vec2 heading;
    char pad78[4];
    unsigned char frames;
    char pad7D[2];
    unsigned char wait;
} State;

struct Moby {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 pos;
    char pad3C[9];
    unsigned char mode;
    unsigned char fired;
    char pad47[0xD];
    union {
        Walker *walker;
        GridNode node;
    } u;
    State *state;
    char pad5C[8];
    int flags;
    int color;
    char pad6C[4];
    float timer;
};

extern Vec3 D_0022F468;
extern float D_0022F478[];
extern float D_0022F484[];
extern GridSlot D_00238AF8[];

extern Moby *func_003200(void);
extern float func_013510(Moby *moby, float *turn, float *turn_rate, Vec3 *point, float *tuning);
extern int func_016500(Vec3 *point);
extern Vec3 *func_019968(void);
extern void func_0199D8(Vec3 *out);
extern int func_026618(Vec3 *from, Vec3 *to);
extern int func_0305C0(Walker *walker, Vec3 *position, Vec2 *heading, float *tuning, unsigned int flags);
extern float func_07D0C0(Moby *moby);
extern int func_07D0E8(Moby *moby, int flag);
extern int func_084C70(Moby *target);
extern void func_123D68(Vec3 *out, Moby *matrix, Vec3 *v);
extern void func_145CD8(Moby *blaster, Moby *moby, Vec3 *point);
extern void func_1A8E40(Moby *moby, int state);
extern int func_1A9270(Moby *moby);
extern int func_1A93C0(Moby *moby);
extern void func_1A9778(Moby *moby);
extern void func_1A9CB0(Moby *moby);
extern void func_1A9F50(Moby *moby);
extern void func_1AA100(Moby *moby);
extern void func_1AA218(Moby *moby);
extern void func_1E1C70(Moby *moby);
extern void func_1E1D10(Moby *moby);
extern void func_1E2038(Moby *moby);
extern void func_1E2060(Moby *moby);
extern void func_1E20A0(Moby *moby);
extern void func_1E2288(Moby *moby);
extern void func_1E2460(Moby *moby);
extern void func_1E2648(Moby *moby);
extern void func_1E26D0(Moby *moby, int state);
extern int func_1E2ED0(Moby *moby);

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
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

static __inline__ GridEntry *GetEntry(GridNode *node)
{
    return &D_00238AF8[node->grid].entries[node->id];
}

static __inline__ void IgnoreNode(GridNode *node)
{
    if (node->id != 0xFFFF)
        GetEntry(node)->flags |= 8;
}

static __inline__ void RestoreNode(GridNode *node)
{
    if (node->id != 0xFFFF)
        GetEntry(node)->flags &= ~8;
}

static __inline__ void GetAimPoint(Vec3 *out, Moby *target)
{
    Copy(out, &target->pos);
    out->y += 0.6f;
}

static __inline__ void GetMuzzle(Vec3 *out, Moby *moby)
{
    func_123D68(out, moby, &D_0022F468);
}

void func_1A8730(Moby *moby)
{
    State *state = moby->state;
    Walker *walker = moby->u.walker;
    Vec3 aim;
    Vec3 muzzle;

    SetHidden(state->blaster, (moby->flags & 0x200) == 0);
    moby->timer -= 1.0f;
    if (state->frames)
        state->frames--;
    if (state->wait)
        state->wait--;
    CoolDown(moby);
    switch (moby->mode) {
    case 2:
        func_1E2060(moby);
        break;
    case 6:
        func_1A8E40(moby, 16);
        break;
    case 16:
        func_1E2648(moby);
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
    case 10:
        if (func_1E2ED0(moby)) {
            if (LengthSquared(&func_003200()->forward) > 1e-05f)
                func_1A8E40(moby, func_1A93C0(moby));
        }
        break;
    case 7:
        func_1E1C70(moby);
        break;
    case 8:
        func_1E1D10(moby);
        break;
    case 9:
        func_1E2038(moby);
        if (!(moby->flags & 6)) {
            state->blaster->color = moby->color;
            state->blaster->flags = (state->blaster->flags & ~0x40) | (moby->flags & 0x40);
        }
        break;
    case 17:
        func_1A9CB0(moby);
        break;
    case 18:
        func_1A9778(moby);
        break;
    case 19:
        if (!moby->fired && func_07D0C0(moby) >= 0.26666668f) {
            func_0199D8(&aim);
            func_145CD8(state->blaster, moby, &aim);
            moby->fired = 1;
        }
        if (func_07D0E8(moby, 0)) {
            if (func_1E2ED0(moby)) {
                if (func_1A9270(moby))
                    func_1A8E40(moby, 17);
                else
                    func_1A8E40(moby, 18);
            } else {
                func_1A8E40(moby, 10);
            }
        }
        break;
    case 20:
        if (!func_1E2ED0(moby)) {
            func_1A8E40(moby, 10);
        } else if (state->frames == 0 && func_016500(&moby->pos)) {
            func_1A8E40(moby, 19);
        } else {
            Vec3 *point = func_019968();

            walker->destination.x = point->x;
            walker->destination.z = point->z;
            func_0305C0(walker, &moby->pos, &state->heading, D_0022F478, 0);
            func_1AA218(moby);
        }
        break;
    case 21:
        func_1A9F50(moby);
        break;
    case 22:
        func_1AA100(moby);
        break;
    case 23:
        if (func_1E2ED0(moby)) {
            func_1A8E40(moby, func_1A93C0(moby));
        } else {
            Moby *target = walker->target;

            if (func_013510(moby, &walker->turn, &walker->turn_rate, &target->pos, D_0022F484) >= 0.99f) {
                State *own;
                int clear;

                GetAimPoint(&aim, target);
                IgnoreNode(&target->u.node);
                own = moby->state;
                GetMuzzle(&muzzle, moby);
                IgnoreNode(&own->node);
                clear = func_026618(&muzzle, &aim);
                RestoreNode(&own->node);
                if ((unsigned char)clear) {
                    RestoreNode(&target->u.node);
                    func_1A8E40(moby, 24);
                    break;
                }
                RestoreNode(&target->u.node);
            }
            func_0305C0(walker, &moby->pos, &state->heading, D_0022F478, 0);
            func_1AA218(moby);
        }
        break;
    case 24:
        if (!moby->fired && func_07D0C0(moby) >= 0.26666668f) {
            GetAimPoint(&aim, walker->target);
            func_145CD8(state->blaster, moby, &aim);
            moby->fired = 1;
        }
        if (func_07D0E8(moby, 0)) {
            if (func_1E2ED0(moby))
                func_1A8E40(moby, func_1A93C0(moby));
            else if (!func_084C70(walker->target))
                func_1A8E40(moby, 24);
            else
                func_1A8E40(moby, 10);
        }
        break;
    }
}
