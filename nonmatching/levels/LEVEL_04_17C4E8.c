/* USA EnemySawTorso update callback. The pinned link has 872 of 880
 * bytes with 216 differing words from +0 at both scoped placements.
 * Retry with the movement output lifetime and the shared state exit.
 */

typedef struct Actor Actor;
typedef struct TimedEffect TimedEffect;
typedef struct Navigation Navigation;

typedef struct {
    float x;
    float y;
    float z;
} Position;

typedef struct {
    float time;
    void *transform;
} AttachmentTimer;

typedef struct {
    unsigned short extend;
    unsigned short retract;
} Animation;

typedef struct {
    float elapsed;
    char pad04[0x48];
    AttachmentTimer timer;
    char pad54[4];
    char effect[0x29];
    unsigned char effect_mode;
    char pad82[6];
    float pose;
    char pose_update[0x28];
    Actor *attachment;
    Actor *target;
    float range;
} SawState;

typedef struct {
    Navigation *navigation;
} SawLinks;

struct Actor {
    char pad00[0x30];
    Position position;
    char pad3c[9];
    unsigned char mode;
    unsigned char target_mode;
    char pad47[0xD];
    SawLinks *links;
    SawState *state;
    char pad5c[8];
    unsigned int flags;
    char pad68[8];
    float time;
};

extern Animation D_0023A940;
extern float D_00244A60[];
extern float D_00244A90[];
extern void func_1F4D08(float *pose, int active);
extern void func_1F4930(void *pose);
extern int func_1A4788(Actor *object, Actor *attachment, AttachmentTimer *timer, float *direction);
extern void func_031D58(SawState *state, Actor *object, float *config, float x, float y);
extern void func_17CB40(Actor *object);
extern int func_1D57E0(Navigation *navigation, Actor *object, float *direction, Position *target);
extern void func_177720(SawState *state, Actor *object, float *direction, float *config, int mode);
extern void func_1E58E8(SawState *state, Actor *object, int trigger, Animation animation);
extern int func_1D5BB8(Navigation *navigation, Actor *object);
extern int func_1D5C38(Navigation *navigation, Actor *object, void (*callback)(Actor *, int),
                       unsigned int mode);
extern void func_17CFB0(Actor *object, int mode);
extern void func_1E75B8(TimedEffect *effect, Actor *object, Navigation *navigation, float elapsed);

void func_17C4E8(Actor *object)
{
    SawState *state = object->state;
    SawLinks *links = object->links;
    float direction[2];
    int trigger = 0;

    state->attachment->flags = (state->attachment->flags & ~0x20)
        | (((object->flags >> 9) ^ 1) & 1) << 5;
    func_1F4D08(&state->pose, 0);
    func_1F4930(state->pose_update);

    if (object->mode == 3) {
        if (!func_1A4788(object, state->attachment, &state->timer, D_00244A90)) {
            func_031D58(state, object, D_00244A60, 0.0f, 0.0f);
            return;
        }
        object->mode = 0;
    } else {
        state->timer.time -= 1.0f;
    }
    if (object->mode == 0)
        func_17CB40(object);

    switch (object->mode) {
    case 0: {
        float dx;
        float dz;
        func_1D57E0(links->navigation, object, direction, &state->target->position);
        func_177720(state, object, direction, D_00244A60, 0);
        dx = state->target->position.x - object->position.x;
        dz = state->target->position.z - object->position.z;
        trigger = dx * dx + dz * dz <= 9.0f;
        break;
    }
    case 1:
        func_1D57E0(links->navigation, object, direction, &state->target->position);
        func_177720(state, object, direction, D_00244A60, 1);
        object->time -= 1.0f;
        if ((state->target->flags & 6) || object->time <= 0.0f)
            object->mode = 0;
        break;
    case 2:
        func_031D58(state, object, D_00244A60, 0.0f, 0.0f);
        break;
    case 4:
        func_1D57E0(links->navigation, object, direction, &state->target->position);
        func_177720(state, object, direction, D_00244A60, 0);
        if ((object->target_mode == 0 && state->target->mode != 2)
            || (object->target_mode == 1 && (unsigned int)(state->target->mode - 2) >= 2))
            object->mode = 0;
        break;
    }

    func_1E58E8(state, object, trigger, D_0023A940);
    if (state->range < 20.0f)
        func_1D5BB8(links->navigation, object);
    func_1D5C38(links->navigation, object, func_17CFB0, state->effect_mode);
    func_1E75B8((TimedEffect *)state->effect, object, links->navigation, state->elapsed);
}
