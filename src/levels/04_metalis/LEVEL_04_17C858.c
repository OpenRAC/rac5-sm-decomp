/* RAC5 role
 * Symbol: func_17C858
 * Name: HandleTimedCarriedObject
 * Kind: inferred
 * Subsystem: Objects / Timed state
 * Confidence: medium
 * Behavior: On message 4 it tries to claim the object through func_1A44F0
 *   and, on success, enters state 3. Otherwise it leaves state 3, lets
 *   func_1E7080 handle the message, and lowers the timer by the elapsed time,
 *   scaled by D_002273A8 for owners of kind 1. When the timer reaches zero it
 *   plays the ending, clears the gauge, releases the actor and returns 3; else
 *   it updates two effects and returns 2. It returns 0 when the message was
 *   refused or handled elsewhere.
 * Evidence: func_17B240 emits an effect for the linked object, func_0B84A8
 *   stores a gauge value by index and func_07FAE8 releases an actor. A
 *   negative elapsed time refills the timer up to 20. The accepted
 *   LEVEL_08:186F80 has the same structure for another object; the class of
 *   the object is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17C858; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17C858 */
typedef struct {
    char pad_00[0x3F];
    unsigned char kind;
} Class;

typedef struct {
    char pad_00[0x40];
    Class *class_data;
} Owner;

typedef struct {
    int target;
} Settings;

typedef struct {
    char pad_00[0x4C];
    char claim[0xC];
    char handler[0x30];
    char spark[4];
    char trail[0x28];
    void *effect;
    char pad_B8[4];
    float timer;
    int gauge;
} Work;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    Work *work;
} Actor;

extern float D_002273A8;
extern char D_00244A90[];

extern int func_1A44F0(Actor *actor, void *claim, void *table);
extern void func_1A4428(Actor *actor, void *effect, void *claim);
extern int func_1E7080(void *handler, Actor *actor, float elapsed, int message, int a3, int a4, int a5, Owner *owner);
extern void func_17B240(void *effect);
extern void func_1D7A28(Actor *actor, int target, void *work, int signature);
extern void func_0B84A8(unsigned int gauge, float value);
extern void func_07FAE8(Actor *actor, int notify);
extern void func_1F4C80(void *spark, Actor *actor, Owner *owner, int value);
extern void func_1F46A8(void *trail, Actor *actor, Owner *owner);

static __inline__ void Finish(Actor *actor, Work *work)
{
    Settings *settings = actor->settings;

    func_17B240(work->effect);
    work->effect = 0;
    func_1D7A28(actor, settings->target, work, 0x5A59F5CB);
    func_0B84A8(work->gauge, 0.0f);
    func_07FAE8(actor, 1);
}

int func_17C858(Actor *actor, float elapsed, int message, int a2, int a3, int a4, Owner *owner)
{
    Work *work = actor->work;

    if (message == 4) {
        if (func_1A44F0(actor, work->claim, D_00244A90) == 0)
            return 0;
        actor->state = 3;
        return 2;
    }
    if (actor->state == 3) {
        func_1A4428(actor, work->effect, work->claim);
        actor->state = 0;
    }
    if (func_1E7080(work->handler, actor, elapsed, message, a2, a3, a4, owner))
        return 0;
    if (elapsed > 0.0f) {
        float timer = work->timer;
        float left;

        if (owner->class_data->kind == 1)
            left = timer - elapsed * D_002273A8;
        else
            left = timer - elapsed;
        work->timer = left;
        if (left <= 0.0f) {
            Finish(actor, work);
            return 3;
        }
    } else {
        work->timer -= elapsed;
        if (work->timer > 20.0f)
            work->timer = 20.0f;
    }
    func_1F4C80(work->spark, actor, owner, 0);
    func_1F46A8(work->trail, actor, owner);
    return 2;
}
