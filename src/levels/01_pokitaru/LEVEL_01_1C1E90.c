/* RAC5 role
 * Symbol: func_1C1E90
 * Name: SetCreatureState
 * Kind: inferred
 * Subsystem: Enemies / Behavior state
 * Confidence: high
 * Behavior: Does nothing when the old and the new state are equal. Otherwise
 *   it finishes the old state (restores the home goal, or frees the slot of
 *   the attached list), clears the movement of the actor, starts the animation
 *   of the new state and sets its timer, a random pause for some states. It
 *   stores the new state number in the actor.
 * Evidence: func_07CD28 starts an animation by index, func_16CC50 and
 *   func_16CA18 free and claim the slot of the attached list, and func_084EF0
 *   gives a random point of a region for states 2 and 12. The names of the 16
 *   states are not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1C1E90; one complete USA placement
 */

/* LEVEL_01.REL:0x1C1E90 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x18];
    unsigned char flags;
    char pad_19[3];
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slots;
} List;

typedef struct {
    float target_x;
    float target_z;
    int step_08;
    int step_0C;
    int goal_10;
    char pad_14[8];
    int move_1C;
    int move_20;
    int move_24;
    char pad_28[4];
    void *region;
    List *list;
    char pad_34[4];
    void *path;
    int next_goal;
} Info;

typedef struct {
    char pad_00[0x68];
    unsigned char started;
    char pad_69[3];
    int home_goal;
    char pad_70[0x10];
    short timer;
    char pad_82[2];
    unsigned char slot;
    unsigned char sound;
    char pad_86;
    unsigned char path_flag;
    char pad_88[2];
    unsigned char alert;
} State;

typedef struct {
    char pad_00[8];
    float speed;
} Pose;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[2];
    Pose *pose;
    char pad_4C[8];
    Info *info;
    State *record;
} Actor;

extern int rand(void);
extern void func_16CC50(List *list, int slot);
extern void func_16CA18(List *list, int slot);
extern void func_07CD28(Actor *actor, unsigned int index, float blend, int restart, int loop, float start);
extern float func_07CC28(Actor *actor, unsigned int index);
extern int func_07CE40(Actor *actor);
extern void func_084EF0(void *region, Vec3 *point);
extern void func_031320(Info *info, Actor *actor, void *path, unsigned char *flag);

static __inline__ void Play(Actor *actor, int index)
{
    func_07CD28(actor, index, 0.15f, 0, 1, 0.0f);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ int RandomInt(int low, int high)
{
    int range = high - low;

    return low + rand() % range;
}

static __inline__ void PickPoint(Info *info)
{
    Vec3 point;

    func_084EF0(info->region, &point);
    info->target_x = point.x;
    info->target_z = point.z;
}

static __inline__ void FollowPath(Info *info, Actor *actor, unsigned char *flag)
{
    func_031320(info, actor, info->path, flag);
}

void func_1C1E90(Actor *actor, unsigned char from, unsigned char to)
{
    State *state;
    Info *info;

    if (from == to)
        return;
    state = actor->record;
    info = actor->info;
    state->sound = 0xFF;
    state->started = 0;
    switch (from) {
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (info->list != 0) {
            Slot *slot = &info->list->slots[state->slot];

            if (slot->flags & 1) {
                if (to == 8)
                    break;
                if (to == 9)
                    break;
                if (to == 6)
                    break;
                if (to == 7)
                    break;
                if (to == 10)
                    break;
                func_16CC50(info->list, state->slot);
            }
        }
        break;
    case 1:
    case 2:
        info->goal_10 = state->home_goal;
        break;
    }
    state->alert = 0;
    if ((from != 6 && to != 7) || (to != 6 && from != 7)) {
        info->move_1C = 0;
        info->move_24 = 0;
        info->move_20 = 0;
        info->step_08 = 0;
        info->step_0C = 0;
    }
    switch (to) {
    case 0:
        state->timer = rand() % 30 + 60;
        Play(actor, 10);
        break;
    case 1:
        if (info->next_goal != 0)
            info->goal_10 = info->next_goal;
        state->timer = 0;
        state->sound = 0x1C;
        Play(actor, 9);
        break;
    case 2:
        if (info->next_goal != 0)
            info->goal_10 = info->next_goal;
        PickPoint(info);
        state->timer = RandomInt(90, 150);
        Play(actor, 15);
        state->started = 1;
        break;
    case 3:
        Play(actor, 14);
        break;
    case 4:
        info->next_goal = 0;
        Play(actor, 13);
        actor->pose->speed = RandomRange(0.6f, 1.4f);
        break;
    case 5:
        FollowPath(info, actor, &state->path_flag);
        func_07CC28(actor, 14);
        break;
    case 6:
        if (info->list != 0)
            func_16CA18(info->list, state->slot);
        if (func_07CE40(actor) != 14)
            Play(actor, 14);
        break;
    case 9:
        Play(actor, 10);
        break;
    case 8:
        Play(actor, 0);
        state->timer = 0;
        state->started = 1;
        break;
    case 10:
        state->timer = 0;
        state->sound = 0x1C;
        Play(actor, 8);
        break;
    case 11:
        Play(actor, 13);
        break;
    case 12:
        PickPoint(info);
        state->timer = RandomInt(90, 150);
        Play(actor, 14);
        break;
    case 13:
        state->timer = 0;
        state->sound = 0x1C;
        Play(actor, 1);
        state->started = 1;
        break;
    case 14:
        if (rand() & 0x1000)
            Play(actor, 2);
        else
            Play(actor, 5);
        break;
    case 7:
    case 15:
        break;
    }
    actor->state = to;
}
