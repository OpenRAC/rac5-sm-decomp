/* Apply an actor transition in Inside Clank. */
/* USA REL, representative placement. 132 code words differ, first at +0x28. Four table entries differ.
   Revisit after the following evidence is available. Compare the shared animation continuation of cases 9 and 11 before changing control flow. */
typedef struct Actor Actor;
typedef struct { float x, y, z; } Vec3;
typedef struct {
    unsigned char pad00[0x18];
    unsigned char flags;
    unsigned char pad19[3];
} LinkEntry;
typedef struct {
    unsigned char pad00[0x58];
    LinkEntry *entries;
} LinkOwner;

typedef struct {
    float target_x, target_z;
    unsigned char pad08[0x2C - 8];
    LinkOwner *owner;
} Motion;

typedef struct {
    unsigned short gate;
    unsigned char pad02;
    unsigned char gate_group;
    unsigned char pad04[0x24 - 4];
    float saved_x, saved_z;
    unsigned char pad2C[0x4C - 0x2C];
    Vec3 position;
    char *results[4];
    Vec3 directions[4];
    unsigned char pad98[0xAA - 0x98];
    unsigned char link_index;
    unsigned char padAB, resume_state, targets_ready;
} StateData;

typedef struct {
    unsigned char pad00[8];
    float rate;
} Animation;

typedef struct { unsigned char data[0x1A]; } GateGroup;

struct Actor {
    unsigned char pad00[0x20];
    Vec3 forward;
    unsigned char pad2C[4];
    Vec3 position;
    unsigned char pad3C[0x45 - 0x3C];
    unsigned char state, state_flag, pad47;
    Animation *animation;
    unsigned char pad4C[8];
    Motion *motion;
    StateData *data;
    unsigned char pad5C[0x70 - 0x5C];
    float timer;
};

extern GateGroup D_00216E78[];
extern int func_1A05D8(Actor *);
extern void func_0797A8(Actor *, unsigned int, float, int, int, float);
extern void func_1B5D08(Actor *, Vec3 *, Vec3 *, char **, int);
extern void func_1604D0(LinkOwner *, int);
extern void func_160648(LinkOwner *, int);
extern float func_1B6858(void);
extern void func_091FB0(GateGroup *, unsigned int);

void func_19FDF8(Actor *actor, unsigned char state)
{
    Motion *motion = actor->motion;
    StateData *data = actor->data;

    if (actor->state == state) {
        return;
    }

    switch (state) {
    case 5:
        func_0797A8(actor, 0, 0.125f, 0, 1, 0.0f);
        goto reset_rate;
    case 6:
        func_0797A8(actor, 0, 0.125f, 0, 1, 0.0f);
        goto reset_rate;
    case 7:
        func_1A05D8(actor);
        func_0797A8(actor, 10, 0.125f, 0, 1, 0.0f);
        actor->state_flag = 0;
        break;
    case 8:
        func_0797A8(actor, 2, 0.125f, 0, 1, 0.0f);
        goto reset_rate;
    case 9:
        func_1B5D08(actor, &data->position, data->directions, data->results, 1);
        data->targets_ready = 1;
        actor->state_flag = 0;
        func_0797A8(actor, 7, 0.125f, 0, 1, 0.0f);
        goto reset_rate;
    case 10:
        func_1604D0(motion->owner, data->link_index);
        actor->state_flag = 0;
        func_0797A8(actor, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 11:
        if (actor->state != 12) {
            func_0797A8(actor, 1, 0.125f, 0, 1, 0.0f);
            actor->animation->rate = func_1B6858();
            actor->state_flag = 0;
        } else {
            actor->state_flag = 1;
            motion->target_x = data->saved_x;
            motion->target_z = data->saved_z;
            func_0797A8(actor, 9, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 12:
        data->resume_state = actor->state == 8 ? 10 : actor->state;
        actor->state_flag = 0;
        func_0797A8(actor, 8, 0.125f, 0, 1, 0.0f);
        goto reset_rate;
    case 13:
        if (data->link_index != 0xFF && (motion->owner->entries[data->link_index].flags & 1)) {
            func_160648(motion->owner, data->link_index);
        }
        actor->timer = 0.0f;
        func_0797A8(actor, 4, 0.125f, 0, 1, actor->timer);
        actor->animation->rate = func_1B6858();
        if (data->gate != 0xFFFF) {
            func_091FB0(&D_00216E78[data->gate_group], data->gate);
            data->gate = 0xFFFF;
        }
        actor->state_flag = 0;
        break;
    case 14:
        motion->target_x = actor->position.x + actor->forward.x * 3.0f;
        motion->target_z = actor->position.z + actor->forward.z * 3.0f;
        func_0797A8(actor, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 15:
        func_0797A8(actor, 3, 0.125f, 0, 1, 0.0f);
        goto reset_rate;
    default:
        break;
    }

    actor->state = state;
    return;

reset_rate:
    actor->animation->rate = func_1B6858();
    actor->state = state;
}
