/* RAC5 role
 * Symbol: func_1C9CD8
 * Name: UpdateTubeController
 * Kind: descriptive
 * Subsystem: Level objects / Tube transport
 * Confidence: high
 * Behavior: Tests whether the player is inside the volume of the controller
 *   and shows or hides its queue of up to ten segments when that changes;
 *   outside it also stops their sounds and returns. Inside it updates the
 *   scrolling of the tube, spawns a segment when the timer runs out and moves
 *   every segment by one sixth of a unit: up to the end height, along the tube
 *   direction, then down from the second path point. A segment that reaches
 *   the end releases the oldest one.
 * Evidence: The method table of the class TubeController names this body
 *   update. func_084D08 tests the position of D_0023E540 against the volume,
 *   func_07CCA0, func_07CE00 and func_081168 release an object and its sound,
 *   and func_1CA0A0 is called when the timer is used up. The meaning of the
 *   scroll table D_00211F00 is unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1C9CD8; one complete USA placement
 */

/* LEVEL_10.REL:0x1C9CD8 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Actor Actor;
typedef struct Volume Volume;
typedef struct Voice Voice;

typedef struct {
    unsigned char pad_00[0x28];
    void (*update)(Actor *actor);
} Methods;

typedef struct {
    unsigned char pad_00[0x10];
    Methods *methods;
} Model;

typedef struct {
    int field_00;
    Vec4 *points;
} Path;

typedef struct {
    Path *path;
    Volume *volume;
} Parameters;

typedef struct {
    Actor *segments[10];
    Voice *voices[10];
    int first;
    int last;
    float length;
    unsigned char rotation[0x28];
    unsigned char scroll[0x20];
} State;

struct Actor {
    unsigned char pad_00[0x20];
    Vec4 direction;
    Vec4 position;
    Model *model;
    unsigned char pad_44;
    unsigned char active;
    unsigned char phase;
    unsigned char pad_47[0xD];
    Parameters *parameters;
    State *state;
    unsigned char pad_5C[8];
    int flags;
    unsigned char pad_68[8];
    float timer;
};

extern Actor D_0023E540;
extern unsigned char D_00211F00[];

extern int func_084D08(const Volume *volume, const Vec4 *point);
extern void func_1C9C60(Actor *actor);
extern void func_1D71D0(void *rotation, void *scroll, void *table);
extern void func_1CA280(Actor *actor);
extern int func_081228(Actor *actor, void (*callback)(Actor *actor), unsigned int priority);
extern void func_1CA0A0(Actor *actor);
extern void func_07CCA0(Actor *actor, int notify);
extern void func_07CE00(Actor *actor);
extern void func_081168(Voice *voice);

static inline Vec4 *PositionOf(Actor *actor)
{
    return &actor->position;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void MoveAlong(Vec4 *position, const Vec4 *direction, float distance)
{
    position->x += direction->x * distance;
    position->y += direction->y * distance;
    position->z += direction->z * distance;
}

static inline void ShowSegments(State *state)
{
    int i;

    for (i = state->first; i != state->last; i = (i + 1) % 10)
        state->segments[i]->flags &= ~0x20;
}

static inline void HideSegments(State *state)
{
    int i;

    for (i = state->first; i != state->last; i = (i + 1) % 10)
        state->segments[i]->flags |= 0x20;
}

void func_1C9CD8(Actor *actor)
{
    Parameters *parameters = actor->parameters;
    State *state = actor->state;
    Vec4 *direction;
    Path *path;
    float end_z;
    int i;
    int next;

    if (func_084D08(parameters->volume, PositionOf(&D_0023E540))) {
        if (actor->active == 0)
            ShowSegments(state);
        actor->active = 1;
    } else {
        if (actor->active == 1)
            HideSegments(state);
        actor->active = 0;
        func_1C9C60(actor);
        return;
    }
    func_1D71D0(state->rotation, state->scroll, D_00211F00);
    func_081228(actor, func_1CA280, 1);
    direction = &actor->direction;
    path = parameters->path;
    if (actor->timer <= 0.0f)
        func_1CA0A0(actor);
    actor->timer -= 1.0f;
    end_z = path->points[0].z;
    for (i = state->first; i != state->last; i = next % 10) {
        Actor *segment = state->segments[i];

        switch (segment->phase) {
        case 0: {
            float excess;

            segment->position.z += 1.0f / 6.0f;
            excess = segment->position.z - end_z;
            if (excess >= 0.0f) {
                segment->position.z -= excess;
                MoveAlong(&segment->position, direction, excess);
                segment->timer = state->length - excess;
                segment->phase = 1;
            }
            break;
        }
        case 1: {
            float distance = 1.0f / 6.0f;

            segment->timer -= distance;
            if (segment->timer <= 0.0f) {
                if (i != state->first) {
                    Actor *old = state->segments[state->first];

                    func_07CCA0(old, 1);
                    if (old->flags & 6)
                        func_07CE00(old);
                    func_081168(state->voices[i]);
                    state->first = i;
                }
                Copy(&segment->position, &path->points[1]);
                next = 2;
                segment->phase = next;
                segment->position.z += segment->timer;
            } else {
                MoveAlong(&segment->position, direction, distance);
            }
            break;
        }
        case 2:
            segment->position.z -= 1.0f / 6.0f;
            break;
        }
        if (segment->model->methods->update != 0)
            segment->model->methods->update(segment);
        next = i + 1;
    }
}
