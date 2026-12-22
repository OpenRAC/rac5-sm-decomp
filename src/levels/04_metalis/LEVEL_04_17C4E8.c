/* RAC5 role
 * Symbol: func_17C4E8
 * Name: UpdateEnemySawTorso
 * Kind: descriptive
 * Subsystem: Moby classes / EnemySawTorso
 * Confidence: high
 * Behavior: Per-frame update of the torso of a saw enemy. It copies one flag
 *   bit of the torso, inverted, to the part it rides on, advances the pose
 *   timers and, in state 3, waits for func_1A4788 before it returns to state
 *   0. States 0, 1 and 4 steer toward the target; state 1 ends when its time
 *   runs out or the target is gone, and state 4 ends when the target leaves
 *   the expected state. It then plays the saw animation, extended when the
 *   target is within 3 units in state 0, and forwards the arrival callback
 *   func_17CFB0.
 * Evidence: The class table names this slot EnemySawTorso::update.
 *   func_1D57E0 yields a direction that func_177720 consumes, and func_1E58E8
 *   takes the pair of animation numbers at D_0023A940 with the range test as
 *   its trigger. The names of the states are not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17C4E8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17C4E8 */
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
    int flags;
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

static __inline__ void SetHidden(Actor *object, int hidden)
{
    object->flags = (object->flags & ~0x20) | ((hidden & 1) << 5);
}

static __inline__ int IsNear(const Position *a, const Position *b, float range)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz <= range * range;
}

static __inline__ unsigned char IsInMode(const Actor *object, int mode)
{
    return object->mode == mode;
}

static __inline__ unsigned char IsActive(const Actor *object)
{
    return object->mode == 2 || object->mode == 3;
}

static __inline__ void ChaseTarget(Actor *object, SawState *state, SawLinks *links, int mode)
{
    float direction[4];

    func_1D57E0(links->navigation, object, direction, &state->target->position);
    func_177720(state, object, direction, D_00244A60, mode);
}

static __inline__ void PlaySaw(Actor *object, SawState *state, int trigger)
{
    Animation animation = D_0023A940;

    func_1E58E8(state, object, trigger, animation);
}

void func_17C4E8(Actor *object)
{
    SawState *state;
    SawLinks *links;
    int trigger;

    state = object->state;
    links = object->links;
    SetHidden(state->attachment, (object->flags >> 9) ^ 1);
    func_1F4D08(&state->pose, 0);
    func_1F4930(state->pose_update);

    if (object->mode == 3) {
        if (func_1A4788(object, state->attachment, &state->timer, D_00244A90)) {
            object->mode = 0;
        } else {
            func_031D58(state, object, D_00244A60, 0.0f, 0.0f);
            return;
        }
    } else {
        state->timer.time -= 1.0f;
    }

    trigger = 0;
    if (object->mode == 0)
        func_17CB40(object);

    switch (object->mode) {
    case 0:
        ChaseTarget(object, state, links, 0);
        trigger = IsNear(&state->target->position, &object->position, 3.0f);
        break;
    case 1:
        ChaseTarget(object, state, links, 1);
        object->time -= 1.0f;
        if ((state->target->flags & 6) || object->time <= 0.0f)
            object->mode = 0;
        break;
    case 2:
        func_031D58(state, object, D_00244A60, 0.0f, 0.0f);
        break;
    case 4:
        ChaseTarget(object, state, links, 0);
        if ((object->target_mode == 0 && !IsInMode(state->target, 2))
            || (object->target_mode == 1 && !IsActive(state->target)))
            object->mode = 0;
        break;
    }

    PlaySaw(object, state, trigger);
    if (state->range < 20.0f)
        func_1D5BB8(links->navigation, object);
    func_1D5C38(links->navigation, object, func_17CFB0, state->effect_mode);
    func_1E75B8((TimedEffect *)state->effect, object, links->navigation, state->elapsed);
}
