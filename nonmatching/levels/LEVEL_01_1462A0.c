/* USA LEVEL_01:1462A0 under gnu-ee-trial / gnu-ee-trial (-quiet -O2 -G0).
 * 564 of 568 bytes, 134 differing words from +0x0.
 * Reopen when the contact helper's argument types and the two timer paths
 * have been checked against its other callers.
 */

/* Update the BeeMineGlove state and dispatch the contact callback. */
typedef struct ContactInfo ContactInfo;

typedef struct {
    int lo;
    int hi;
} Pair;

typedef struct {
    char pad_00[0xD4];
    unsigned int flags;
    char pad_D8[0xF8 - 0xD8];
    int variant;
} Actor;

typedef struct {
    Actor *actor;
    float direction[3];
    int mode;
    float cooldown;
    float active_time;
    unsigned char contact[0x45 - 0x1C];
    unsigned char hit;
} State;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;
    unsigned char finished;
    char pad_47[0x58 - 0x47];
    State *state;
} Obj;

typedef struct {
    char pad_00[0x24];
    int mode;
} Session;

extern ContactInfo D_00391A30;
extern Session *D_001F3FAC;
extern int func_024628(int slot, int variant);
extern Pair func_03BC48(Actor *actor);
extern void func_03A040(void *actor, int enable);
extern short func_03B158(char *actor);
extern int func_07CAB8(char *obj, int flag);
extern int func_023CC8(char *actor);
extern char *func_03B410(char *actor);
extern int func_06AB80(char *actor);
extern int func_06B258(Obj *obj, char *transform, int alternate, float *direction,
                       unsigned char *contact, ContactInfo *info, int mode);
extern void func_146818(Obj *obj, float *direction);

void func_1462A0(Obj *obj, float step)
{
    State *state = obj->state;
    Actor *actor = state->actor;
    Pair flags;

    func_024628(6, actor->variant);
    flags = func_03BC48(actor);
    func_03A040(actor, 0);

    if (state->active_time != 0.0f) {
        short actor_state;

        state->active_time -= step;
        actor_state = func_03B158((char *)actor);
        if (state->active_time <= 0.0f ||
            ((flags.lo & 0x20) != 0 && actor_state != 30 && actor_state != 1 &&
             state->active_time <= 0.10000193119049072f)) {
            state->active_time = 0.0f;
            obj->finished = 1;
        }
    }

    state->cooldown -= step;
    if (state->cooldown < 0.0f)
        state->cooldown = 0.0f;

    if (state->mode == 4 && func_07CAB8((char *)obj, 0) != 0)
        obj->mode = 0;

    if (state->cooldown == 0.0f && func_023CC8((char *)actor) != 0 &&
        (flags.lo & 0x20) != 0) {
        char *transform = func_03B410((char *)actor);
        int alternate = func_06AB80((char *)actor);

        state->hit = func_06B258(obj, transform, alternate, state->direction,
                                 state->contact, &D_00391A30, 0);
        if (state->hit != 0 && (obj->mode == 0 || obj->mode == 5)) {
            unsigned int mask = D_001F3FAC->mode == 2 ? 0x2200 : 0x2000;

            if ((actor->flags & mask) != 0)
                func_146818(obj, state->direction);
        }
    }
}
