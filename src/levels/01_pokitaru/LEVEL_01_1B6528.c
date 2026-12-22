/* RAC5 role
 * Symbol: func_1B6528
 * Name: SwarmManager::update
 * Kind: inferred
 * Subsystem: Enemies / Swarm
 * Confidence: medium
 * Behavior: Runs a swarm manager that has four active states. State 1 counts
 *   up to 60 and moves to state 2; states 2 and 4 run a proximity check with
 *   different limits. When the check succeeds or state 3 is active, it enters
 *   state 3, collects targets and sends each ready member its target.
 *   Otherwise, if an event query succeeds, it enters state 4 and sends each
 *   ready member a target or a pose. When either step fails it falls back to
 *   state 2 and resets the members.
 * Evidence: The function is installed as the update callback of the class
 *   whose name table entry is SwarmManager. func_1B6868 and func_1B6A30 fill
 *   the member and pose arrays, func_170108 and func_170120 store a target or
 *   a pose in a member. The meaning of the event numbers passed to func_024C98
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1B6528; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1B6528 */
typedef struct Object Object;

typedef struct {
    int kind;
    int target;
    float offset[3];
} Pose;

typedef struct {
    char pad_00[0xF8];
    int event_F8;
} Config;

typedef struct {
    Config *config_00;
    Pose poses_04[5];
    Object *members_68[5];
    unsigned int count_7C;
} SwarmData;

struct Object {
    char pad_00[0x45];
    unsigned char state_45;
    char pad_46[0x12];
    SwarmData *data_58;
    char pad_5C[0x14];
    float timer_70;
};

extern int func_1B6830(Object *o, float limit);
extern void func_1B6A00(Object *o);
extern int func_024C98(int a, int b, int c);
extern void func_1B67D0(Object *o);
extern int func_1B6A30(Object *o);
extern int func_1B6868(Object *o);
extern void func_170108(Object *member, int target, int mode);
extern void func_170120(Object *member, Pose *pose, int mode);

static __inline__ void SendTargets(SwarmData *data)
{
    Object *member;
    unsigned int i;

    for (i = 0; i < data->count_7C; i++) {
        member = data->members_68[i];
        if ((member->state_45 == 5 || member->state_45 == 3) && data->poses_04[i].kind == 0) {
            func_170108(member, data->poses_04[i].target, 1);
        }
    }
}

static __inline__ void SendPoses(SwarmData *data)
{
    Object *member;
    unsigned int i;

    for (i = 0; i < 5; i++) {
        member = data->members_68[i];
        if (member != 0 && (member->state_45 == 5 || member->state_45 == 3)) {
            switch (data->poses_04[i].kind) {
            case 0:
                func_170108(member, data->poses_04[i].target, 2);
                break;
            case 1:
                func_170120(member, &data->poses_04[i], 2);
                break;
            }
        }
    }
}

void func_1B6528(Object *o)
{
    SwarmData *data;
    Config *config;
    int done;

    done = 0;
    data = o->data_58;
    config = data->config_00;
    if (o->state_45 == 1 && (o->timer_70 += 1.0f) > 60.0f) {
        o->state_45 = 2;
    } else if (o->state_45 == 2) {
        o->timer_70 = 12.0f;
        data->count_7C = 0;
        done = func_1B6830(o, 6.0f);
    } else if (o->state_45 == 4) {
        done = func_1B6830(o, 15.0f);
        if (done) {
            func_1B6A00(o);
        }
    }
    if (done || o->state_45 == 3) {
        o->state_45 = 3;
        func_1B67D0(o);
        if (func_1B6868(o)) {
            SendTargets(data);
        } else {
            o->state_45 = 2;
            func_1B6A00(o);
        }
    } else if (func_024C98(6, 0xD, config->event_F8) && o->state_45 >= 2) {
        o->state_45 = 4;
        func_1B67D0(o);
        if (!func_1B6A30(o)) {
            o->state_45 = 2;
            func_1B6A00(o);
        } else {
            SendPoses(data);
        }
    }
}
