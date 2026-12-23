/* RAC5 role
 * Symbol: func_1C1950
 * Name: HandleGroupEnemyDamage
 * Kind: descriptive
 * Subsystem: Actors / Damage
 * Confidence: medium
 * Behavior: Damage and event handler of an enemy that belongs to a group.
 *   Once the enemy is in a final mode every event but 7 is refused with 1.
 *   Events 6 and 7 are passed on to the group member function, event 10
 *   removes the enemy. The group's flag 4 of the member is cleared and the
 *   damage is added. When the limit from the level and difficulty table is
 *   reached, the enemy leaves the collision grid and changes to mode 13 or, in
 *   two of three cases, gets a random outward velocity and changes to mode 14.
 *   Otherwise a reaction strength above zero starts or refreshes the
 *   knock-back mode 10 with a direction away from the hit.
 * Evidence: func_028290 gives the difficulty column of the tuning table
 *   D_00219E00, func_0170C0 sets a member flag, func_095858 removes a grid
 *   entry, func_1CDBC8 fills a random outward velocity and func_0146C0 the
 *   horizontal direction. func_1C1E90 is the state change function of the same
 *   enemy. The class of the enemy and the names of the modes are not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1C1950; one complete USA placement
 */

/* LEVEL_01.REL:0x1C1950 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 direction;
    float speed;
} Motion;

typedef struct {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
} Member;

typedef struct {
    char pad00[0x58];
    Member *members;
} Group;

typedef struct {
    char pad00[0x30];
    Group *group;
} Settings;

typedef struct {
    unsigned short slot;
    char pad02;
    unsigned char pool;
} GridHandle;

typedef struct {
    char pad00[0x10];
    GridHandle handle;
    char pad14[0x20];
    Motion motion;
    char pad44[0x2C];
    float damage;
    char pad74[8];
    int stagger;
    char pad80[4];
    unsigned char member;
    char pad85[7];
    unsigned char was_calm;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    Settings *settings;
    State *state;
    char pad5C[8];
    unsigned int flags;
} Actor;

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    float values[15][4][4];
} TuningTable;

extern TuningTable D_00219E00;
extern int D_0021A7F0;
extern Pool D_0022F6F8[];
extern float D_00229540[];
extern float D_00229550[];

extern int rand(void);
extern int func_028290(void);
extern void func_0146C0(Motion *out, Actor *actor, const Vec3 *from, const Vec3 *direction, Actor *other);
extern void func_0170C0(Actor *actor, int enabled, Group *group, unsigned char member);
extern void func_07C670(Actor *actor, int notify);
extern void func_095858(Pool *pool, unsigned int slot);
extern void func_1C1E90(Actor *actor, int from, int to);
extern void func_1CDBC8(float speed, float spread, Motion *out, Actor *actor, const Vec3 *from, const Vec3 *direction, Actor *other);

static __inline__ float GetTuning(int column)
{
    return D_00219E00.values[D_0021A7F0 - 1][func_028290()][column];
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ void RemoveFromGrid(Pool *pool, GridHandle *handle)
{
    if (handle->slot != 0xFFFF) {
        func_095858(pool, handle->slot);
        handle->slot = 0xFFFF;
    }
}

int func_1C1950(float amount, Actor *actor, int event, int reaction, const Vec3 *from, const Vec3 *direction, Actor *other)
{
    Settings *settings = actor->settings;
    State *state = actor->state;
    Motion *motion;
    float limit;

    if (actor->mode >= 13 && event != 7) {
        return 1;
    }
    limit = GetTuning(1);
    if (event == 6 && state->damage < limit) {
        func_0170C0(actor, 1, settings->group, state->member);
    } else if (event != 7) {
        if (event == 10) {
finish:
            func_07C670(actor, 1);
            return 3;
        }
    } else {
        func_0170C0(actor, 0, settings->group, state->member);
    }
    if (settings->group != 0) {
        Member *member = &settings->group->members[state->member];

        member->flags &= ~4;
    }
    state->damage += amount;
    if (state->damage >= limit) {
        func_0170C0(actor, 0, settings->group, state->member);
        if (event == 11) {
            goto finish;
        }
        actor->flags |= 8;
        RemoveFromGrid(&D_0022F6F8[state->handle.pool], &state->handle);
        if (RandomInt(3) == 0) {
            func_1C1E90(actor, actor->mode, 13);
        } else {
            func_1CDBC8(D_00229540[reaction], D_00229550[reaction], &state->motion, actor, from, direction, other);
            func_1C1E90(actor, actor->mode, 14);
        }
        return 3;
    }
    if (reaction != 0) {
        if (state->stagger != 0) {
            if (actor->mode == 10) {
                motion = &state->motion;
                func_0146C0(motion, actor, from, direction, other);
                motion->speed = 0.0f;
            }
        } else {
            state->was_calm = actor->mode < 3;
            state->stagger = 15;
            motion = &state->motion;
            func_0146C0(motion, actor, from, direction, other);
            motion->speed = 0.0f;
            func_1C1E90(actor, 0xFF, 10);
        }
    }
    return 2;
}
