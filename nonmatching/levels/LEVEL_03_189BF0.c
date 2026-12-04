/* USA LEVEL_03.REL:189BF0. Updates a lift controller and its linked platforms.
 * Measured with pinned and gnu-ee-trial.
 * LEVEL_03.REL:189BF0: 860/804 linked bytes,
 * 205 differing words, first difference +0x4.
 * Reopen when the following can be tested. Reconcile the return types of the
 * three timer wrappers and chase the class dispatcher for the callback ABI.
 */

struct Actor;

struct ObjectMethods {
    char pad00[0x28];
    void (*activate)(struct Actor *);
};

struct ObjectClass {
    char pad00[0x10];
    const struct ObjectMethods *methods;
};

struct LiftState {
    float phase;
    float step;
    int trigger;
    int pad0c;
    struct Actor *parts[10];
};

struct Actor {
    char pad00[0x34];
    float y;
    char pad38[8];
    const struct ObjectClass *type;
    unsigned char pad44;
    unsigned char state;
    unsigned char entered;
    char pad47[0xd];
    struct LiftState *lift;
    char pad58[0xc];
    unsigned int flags;
};

extern int func_039F88(void);
extern int func_039FD8(void);
extern float func_03A028(void);
extern void func_027360(int index, unsigned char set, unsigned char clear);

static __inline__ float Ease(float phase)
{
    return phase * phase * -2.0f * phase + phase * phase * 3.0f;
}

void func_189BF0(struct Actor *actor)
{
    struct LiftState *lift = actor->lift;
    struct Actor **part;
    float phase, delta;
    unsigned int i;

    if (actor->state == 0) {
        if (func_039F88() && func_039FD8() == lift->trigger) {
            phase = func_03A028();
            lift->phase = phase;
            part = lift->parts;
            if (phase < 0.99f) {
                if (phase <= 0.0001f)
                    delta = -3.0f - part[0]->y;
                else if (0.999f <= phase)
                    delta = 7.0f - part[0]->y;
                else
                    delta = Ease(phase) * 10.0f - 3.0f - part[0]->y;
                for (i = 0; i < 10; i++) {
                    part[i]->flags &= ~0x20u;
                    part[i]->y += delta;
                }
            } else {
                func_027360(0x2d, 1, 0xff);
                actor->state = 1;
                for (i = 0; i < 10; i++) {
                    struct Actor *item = part[i];
                    void (*activate)(struct Actor *);
                    item->flags &= ~0x10u;
                    activate = item->type->methods->activate;
                    if (activate)
                        activate(item);
                }
            }
            actor->entered = 1;
        } else if (actor->entered != 0) {
            lift->phase = 1.0f - lift->phase;
            actor->state = 2;
            actor->entered = 0;
            for (i = 0; i < 10; i++)
                lift->parts[i]->flags = (lift->parts[i]->flags & ~0x20u) | 0x10;
        }
    } else if (actor->state == 2) {
        phase = lift->phase;
        part = lift->parts;
        if (phase <= 0.0001f)
            delta = 7.0f - part[0]->y;
        else if (0.999f <= phase)
            delta = -3.0f - part[0]->y;
        else
            delta = Ease(phase) * -10.0f + 7.0f - part[0]->y;
        for (i = 0; i < 10; i++)
            part[i]->y += delta;
        lift->phase += lift->step;
        if (1.0f < lift->phase)
            actor->state = 0;
    }
}
