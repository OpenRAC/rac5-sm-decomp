/* RAC5 role
 * Symbol: func_19AB78
 * Name: HandleContinuousDamage
 * Kind: inferred
 * Subsystem: Actors / Hit reaction
 * Confidence: medium
 * Behavior: Returns 1 at once in states 4 and 5 or for message 4. Otherwise
 *   it lowers the actor's timer by the elapsed time, scaled by D_002576A8 for
 *   owners of kind 1. When the timer runs out it enters state 4, spawns the
 *   settings' object, scatters debris, starts the motion from D_0026D988 and
 *   returns 3. In all other cases it enters state 3, restarts motion 7, clears
 *   three values and returns 2; a negative elapsed time refills the timer up
 *   to 20.
 * Evidence: func_1F9DB0 spawns from the settings, func_20A188 computes
 *   debris directions from two speeds, and func_084C98 starts a motion by
 *   index with a blend time. That the elapsed time stands for a continuous
 *   weapon hit is inferred from the timer.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19AB78; one complete USA placement
 */

/* LEVEL_08.REL:0x19AB78 */
typedef struct {
    char pad_00[0x3F];
    unsigned char kind;
} Class;

typedef struct {
    char pad_00[0x40];
    Class *class_data;
} Owner;

typedef struct {
    void *spawner;
} Settings;

typedef struct {
    float unk_00;
    char pad_04[0x40];
    float debris[8];
    float timer;
    char pad_68[0xC];
    float unk_74;
    float unk_78;
    char pad_7C[2];
    unsigned char active;
    unsigned char animation;
} Work;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    unsigned char step;
    char pad_47[0xD];
    Settings *settings;
    Work *work;
    char pad_5C[8];
    int flags;
} Actor;

typedef struct {
    unsigned char animation;
    unsigned char unk_01;
    unsigned char unk_02;
    unsigned char blend;
} Motion;

extern float D_002576A8;
extern Motion D_0026D988;

extern void func_1997D0(Actor *actor);
extern void func_1F9DB0(void *spawner, Actor *actor);
extern void func_20A188(float speed, float spread, float *debris, Actor *actor, float *from, float *direction, Owner *owner);
extern void func_084C98(Actor *actor, unsigned int animation, float blend, int a2, int a3, float start);

int func_19AB78(Actor *actor, float elapsed, int message, int a2, float *from, float *direction, Owner *owner)
{
    Settings *settings;
    Work *work;

    if (actor->state == 4 || actor->state == 5 || message == 4)
        return 1;
    settings = actor->settings;
    work = actor->work;
    func_1997D0(actor);
    if (elapsed > 0.0f) {
        float timer = work->timer;
        float left;

        if (owner->class_data->kind == 1)
            left = timer - elapsed * D_002576A8;
        else
            left = timer - elapsed;
        work->timer = left;
        if (left <= 0.0f) {
            Motion motion;

            actor->state = 4;
            func_1F9DB0(settings->spawner, actor);
            actor->flags &= ~0x10;
            func_20A188(0.26666668f, 0.23333335f, work->debris, actor, from, direction, owner);
            motion = D_0026D988;
            actor->step = 0;
            actor->flags |= 8;
            func_084C98(actor, motion.animation, motion.blend * 0.01f, 0, 1, 0.0f);
            return 3;
        }
    } else {
        work->timer -= elapsed;
        if (work->timer > 20.0f)
            work->timer = 20.0f;
    }
    actor->state = 3;
    work->animation = 7;
    func_084C98(actor, 7, 0.15f, 0, 1, 0.0f);
    work->active = 1;
    work->unk_00 = 0.0f;
    work->unk_74 = 0.0f;
    work->unk_78 = 0.0f;
    return 2;
}
