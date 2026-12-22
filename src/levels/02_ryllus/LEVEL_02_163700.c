/* RAC5 role
 * Symbol: func_163700
 * Name: SetBuryBlossomState
 * Kind: descriptive
 * Subsystem: Objects / BuryBlossom
 * Confidence: high
 * Behavior: Changes the state of a bury blossom and does nothing when the
 *   old and the new state are equal. Each of the states 1 to 11 starts its own
 *   animation with a blend time of 0.15; some also set the playback rate (a
 *   random one in state 2), a timer or a flag, and state 11 takes the object
 *   out of the list it is attached to. State 0 prepares an animation and
 *   continues as state 1. State 12 sets a 30 tick timer, drops two attached
 *   records, installs func_1644A0 as the animation callback and refreshes the
 *   object. The new state is stored at +0x45.
 * Evidence: LEVEL_02_162E70, the activate callback of the class BuryBlossom,
 *   calls it with the previous state 0xFF, and LEVEL_02_163540 calls it with
 *   states 10 and 11. func_0834F8 and func_0835F8 select an animation by
 *   number. The names of the single states and the purpose of func_1644A0 are
 *   not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x163700; one complete USA placement
 */

/* LEVEL_02.REL:0x163700 */
typedef struct Actor Actor;
typedef struct Attachment Attachment;

struct Attachment {
    Attachment *next;
    unsigned char pad04[0x14 - 4];
    Attachment *previous;
};

typedef struct {
    unsigned char pad00[0x48];
    Attachment attachment;
    unsigned char pad60[0x74 - 0x60];
    unsigned char state_flag;
} ActorState;

typedef struct {
    unsigned char pad00[8];
    float rate;
    unsigned char pad0C[0xDC - 0x0C];
    void (*update)(Actor *);
} AnimNode;

struct Actor {
    unsigned char pad00[0x45];
    unsigned char state, state_flag, pad47;
    AnimNode *animation;
    unsigned char pad4C[0x58 - 0x4C];
    ActorState *data;
    unsigned char pad5C[8];
    unsigned int flags;
    unsigned int count;
    unsigned char pad6C[4];
    float timer;
};

extern float func_0834F8(Actor *, unsigned int);
extern void func_0835F8(Actor *, unsigned int, float, int, int, float);
extern void func_07ACB0(void *);
extern void func_07B910(void *);
extern void func_088CE0(Actor *);
extern void func_1644A0(Actor *);
extern int rand(void);

static __inline__ void Unlink(Attachment *attachment)
{
    if (attachment->previous) {
        attachment->previous->next = attachment->next;
        if (attachment->next) {
            attachment->next->previous = attachment->previous;
        }
        attachment->previous = 0;
    }
}

void func_163700(Actor *actor, unsigned char old_state, unsigned char state)
{
    ActorState *data;
    float spread, fraction;

    if (old_state == state) {
        return;
    }
    data = actor->data;
    if (state != 8) {
        data->state_flag = 0;
    }

    switch (state) {
    case 0:
        func_0834F8(actor, 6);
        state = 1;
        break;
    case 1:
        func_0835F8(actor, 6, 0.15f, 0, 1, 0.0f);
        break;
    case 2:
        func_0835F8(actor, 8, 0.15f, 0, 1, 0.0f);
        spread = 1.2f - 0.8f;
        fraction = (float)rand() * (1.0f / 2147483648.0f);
        actor->animation->rate = fraction * spread + 0.8f;
        break;
    case 3:
        func_0835F8(actor, 7, 0.15f, 0, 1, 0.0f);
        break;
    case 4:
        func_0835F8(actor, 4, 0.15f, 0, 1, 0.0f);
        break;
    case 5:
        actor->timer = 7.0f;
        func_0835F8(actor, 3, 0.15f, 0, 1, 0.0f);
        break;
    case 6:
        actor->state_flag = 0;
        func_0835F8(actor, 5, 0.15f, 0, 1, 0.0f);
        break;
    case 7:
        func_0835F8(actor, 9, 0.15f, 0, 1, 0.0f);
        actor->animation->rate = 2.0f;
        break;
    case 8:
        func_0835F8(actor, 10, 0.15f, 0, 1, 0.0f);
        break;
    case 9:
        func_0835F8(actor, 0, 0.15f, 0, 1, 0.0f);
        break;
    case 10:
        func_0835F8(actor, 2, 0.15f, 0, 1, 0.0f);
        actor->animation->rate = 1.5f;
        break;
    case 11:
        actor->flags |= 8;
        func_0835F8(actor, 1, 0.15f, 0, 1, 0.0f);
        Unlink(&data->attachment);
        break;
    case 12:
        actor->count = -1;
        actor->flags |= 0x40;
        actor->timer = 30.0f;
        func_07ACB0(actor);
        func_07B910(actor);
        actor->animation->update = func_1644A0;
        func_088CE0(actor);
        break;
    }

    actor->state = state;
}
