/* RAC5 role
 * Symbol: func_19A908
 * Name: HandleTimedActorEvent
 * Kind: descriptive
 * Subsystem: Actors / Lifetime
 * Confidence: medium
 * Behavior: In state 9 it ignores every event but 7. Events 6 and 7 start or
 *   stop the actor's effect, and event 10 removes the actor at once. Otherwise
 *   it lowers the lifetime by the elapsed time: at zero it stops the effect
 *   and either removes the actor (event 11) or marks it and enters state 9;
 *   before that it enters state 8 with a wait of 3 when no wait is running. It
 *   returns 0 when ignored, 3 when removed or finished, else 2.
 * Evidence: func_016758 switches the actor's flag bits, func_162870 informs
 *   the parent about the freed slot, and func_079CF8 or func_07FE28 release
 *   the actor. What states 8 and 9 mean and the names of the events are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x19A908; one complete USA placement
 */

/* LEVEL_05.REL:0x19A908 */
typedef struct Actor Actor;

typedef struct {
    char pad_00[8];
    Actor *parent;
} Settings;

typedef struct {
    char pad_00[0x1C];
    float lifetime;
    char pad_20[4];
    float wait;
    char pad_28[0x10];
    unsigned char slot;
} Work;

struct Actor {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    Work *work;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct ActorSlots ActorSlots;

extern void func_016758(Actor *actor, int enabled, ActorSlots *slots, unsigned char index);
extern void func_079CF8(Actor *actor, int notify);
extern void func_07FE28(Actor *actor);
extern void func_162870(Actor *parent, unsigned int slot);
extern void func_19AB60(Actor *actor, int state);

static __inline__ void Detach(Actor *actor, Work *work)
{
    actor->flags |= 0x400;
    func_162870(actor->settings->parent, work->slot);
    func_07FE28(actor);
}

int func_19A908(Actor *actor, int event, float elapsed)
{
    Work *work;

    if (actor->state == 9 && event != 7)
        return 0;

    work = actor->work;
    if (event == 6 && work->lifetime > 0.0f) {
        func_016758(actor, 1, 0, 0);
    } else if (event == 7) {
        func_016758(actor, 0, 0, 0);
    } else if (event == 10) {
        if (actor->settings->parent != 0) {
            Detach(actor, work);
        } else {
            func_079CF8(actor, 1);
        }
        return 3;
    }

    work->lifetime -= elapsed;
    if (work->lifetime <= 0.0f) {
        func_016758(actor, 0, 0, 0);
        if (event == 11) {
            if (actor->settings->parent != 0) {
                Detach(actor, work);
                return 3;
            }
            func_079CF8(actor, 1);
            return 3;
        }
        actor->flags |= 8;
        func_19AB60(actor, 9);
        return 3;
    }
    if (!(work->wait > 0.0f) && actor->state != 8) {
        work->wait = 3.0f;
        func_19AB60(actor, 8);
    }
    return 2;
}
