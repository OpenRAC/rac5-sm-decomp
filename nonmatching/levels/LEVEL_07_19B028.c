/* LEVEL_07.REL [0x19B028, 0x19B374). Pinned link: 856/844 bytes, first differing word +0x0.
 * Revisit float constant lifetimes and the trainer notification argument contract.
 */
typedef struct Actor {
    char pad00[0x45];
    unsigned char state;
} Actor;

typedef struct {
    Actor *trigger;
    Actor *after_dialog;
    char pad08[8];
    Actor *stage_actor;
    Actor *stage_gate;
    Actor *finish_trigger;
    Actor *alternate_trigger;
} Parameters;

typedef struct {
    unsigned int flags;
    float intro_time;
    float repeat_time;
    float followup_time;
    float stage_time;
    float finish_time;
} Timers;

typedef struct {
    char pad00[0x54];
    Parameters *parameters;
    Timers *timers;
} Controller;

typedef struct {
    char pad00[0x0C];
    Actor *actor;
} ActorLink;

extern char D_0024AA40[];
extern int D_0024B3E0;
extern ActorLink *D_0021D05C;
extern char D_00239428[];
extern char D_00239440[];
extern char D_00239458[];
extern char D_00239470[];
extern char D_00239488[];

extern int func_025490(int category, int selector);
extern int func_086800(void *region, void *position);
extern char *func_1354B0(int key);
extern void func_0D8FB0(int mode, const char *text, int option, int flags);
extern int func_0B5CC8(int key);
extern int func_0B55C0(void *key);
extern void func_0B5C98(void *message, void *key, void *link);
extern unsigned int func_027810(int index, unsigned int bit);

void func_19B028(Controller *controller)
{
    const float tick = 0.033333335f;
    Timers *timers = controller->timers;
    Parameters *parameters = controller->parameters;
    char *position = D_0024AA40 + 0x30;

    if (func_025490(0x12, -1)) {
        if (func_086800(parameters->trigger, position)) {
            timers->intro_time += tick;
            if (timers->intro_time >= 60.0f) {
                func_0B5CC8(-0x40);
                timers->intro_time = 0.0f;
            }
            if (!func_0B55C0((void *)-0x40)) {
                func_0B5C98(D_00239428, (void *)-0x40, (void *)-1);
                timers->repeat_time = 0.0f;
                timers->flags |= 3;
                timers->followup_time = 0.0f;
            }
        } else if (timers->flags & 1u) {
            if (D_0024B3E0 == 0x12) {
                timers->flags &= ~1u;
                return;
            }
            timers->repeat_time += tick;
            if (timers->repeat_time >= 10.0f)
                func_0B5C98(D_00239440, (void *)-0x41, (void *)-1);
        }

        if (!func_0B55C0((void *)-0x42) && (timers->flags & 2u)) {
            timers->followup_time += tick;
            if (timers->followup_time >= 30.0f || parameters->after_dialog->state == 2)
                func_0B5C98(D_00239458, (void *)-0x42, (void *)-1);
        }
    } else if (func_086800(parameters->alternate_trigger, position)) {
        func_0D8FB0(0, func_1354B0(0x300), 0, 0);
    }

    if (!func_0B55C0((void *)-0x45) &&
        parameters->stage_actor->state == 10 &&
        !(timers->flags & 4u) &&
        parameters->stage_gate->state == 0) {
        if (D_0021D05C->actor->state == 2)
            timers->stage_time = 0.0f;
        timers->stage_time += tick;
        if (timers->stage_time >= 30.0f)
            func_0B5C98(D_00239470, (void *)-0x45, (void *)-1);
    }

    if (func_027810(0x32, 2) &&
        !func_0B55C0((void *)-0x46) &&
        !(timers->flags & 4u)) {
        if (func_086800(parameters->finish_trigger, position))
            timers->flags |= 4;
        timers->finish_time += tick;
        if (timers->finish_time >= 30.0f)
            func_0B5C98(D_00239488, (void *)-0x46, (void *)-1);
    }
}
