/* Apply an actor transition in the third multiplayer arena. */
/* USA REL, representative placement. 137 code words differ, first at +0x10. Five table entries differ.
   Revisit after the following evidence is available. Recover the transition byte lifetime across the paired cases and keep the rand relocation. */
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
    unsigned char pad98[0xAC - 0x98];
    unsigned char link_index;
    unsigned char padAD, resume_state, targets_ready;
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

extern GateGroup D_001DE778[];
extern int func_17AA40(Actor *);
extern void func_06F370(Actor *, unsigned int, float, int, int, float);
extern void func_188970(Actor *, Vec3 *, Vec3 *, char **, int);
extern void func_149300(LinkOwner *, int);
extern void func_1494E8(LinkOwner *, int);
extern float func_1894C0(void);
extern void func_085D88(GateGroup *, unsigned int);
extern int rand(void);

void func_17A3F0(Actor *actor, unsigned char state)
{
    Motion *motion = actor->motion;
    StateData *data = actor->data;
    float spread, fraction;

    if (actor->state == state) {
        return;
    }

    switch (state) {
    case 7:
        func_06F370(actor, 0, 0.125f, 0, 1, 0.0f);
        goto reset_rate;
    case 8:
        func_06F370(actor, 0, 0.125f, 0, 1, 0.0f);
        goto reset_rate;
    case 9:
        func_17AA40(actor);
        func_06F370(actor, 10, 0.125f, 0, 1, 0.0f);
        actor->state_flag = 0;
        break;
    case 10:
        actor->state_flag = 0;
        spread = 0.75f;
        fraction = (float)rand() * (1.0f / 2147483648.0f);
        actor->timer = fraction * spread + 0.0f;
        func_06F370(actor, 2, 0.125f, 0, 1, 0.0f);
        goto reset_rate;
    case 11:
        func_188970(actor, &data->position, data->directions, data->results, 1);
        data->targets_ready = 1;
        actor->state_flag = 0;
        func_06F370(actor, 7, 0.125f, 0, 1, 0.0f);
        goto reset_rate;
    case 12:
        actor->state_flag = 0;
        func_06F370(actor, 9, 0.125f, 0, 1, 0.0f);
        func_149300(motion->owner, data->link_index);
        break;
    case 13:
        if (actor->state == 14) {
            actor->state_flag = 1;
            motion->target_x = data->saved_x;
            motion->target_z = data->saved_z;
            func_06F370(actor, 9, 0.125f, 0, 1, 0.0f);
        } else {
            func_06F370(actor, 1, 0.125f, 0, 1, 0.0f);
            actor->animation->rate = func_1894C0();
            actor->state_flag = 0;
        }
        break;
    case 14:
        data->resume_state = actor->state == 10 ? 12 : actor->state;
        func_06F370(actor, 8, 0.125f, 0, 1, 0.0f);
        goto reset_rate;
    case 15:
        if (data->link_index != 0xFF && (motion->owner->entries[data->link_index].flags & 1)) {
            func_1494E8(motion->owner, data->link_index);
        }
        actor->timer = 0.0f;
        func_06F370(actor, 4, 0.125f, 0, 1, actor->timer);
        actor->animation->rate = func_1894C0();
        if (data->gate != 0xFFFF) {
            func_085D88(&D_001DE778[data->gate_group], data->gate);
            data->gate = 0xFFFF;
        }
        actor->state_flag = 0;
        break;
    default:
        break;
    }

    actor->state = state;
    return;

reset_rate:
    actor->animation->rate = func_1894C0();
    actor->state = state;
}
