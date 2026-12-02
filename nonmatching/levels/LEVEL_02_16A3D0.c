/* USA LEVEL_02.REL 0x16A3D0, 416-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 404 bytes, 86 differing words, first at +0x30.
 * The first block diverges at the conditional class flag/transition
 * logic; the callback arguments are reconstructed from the call and its
 * sibling dispatch.
 * To reopen, recover the flag tests and confirm the delta record size
 * across class +0x20 callback implementations.
 */

typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    float x, y, z, w;
} Position;

struct Object;

typedef struct {
    char pad[0x20];
    int (*hit)(struct Object *, int, int, float *, char *, struct Object *, float);
} Class;

typedef struct {
    char pad[0x1c];
    struct Object *target;
    char gap[0x39];
    unsigned char flags;
} State;

typedef struct Object {
    char pad[0x30];
    Position position;
    Class *class_data;
    char pad2[1];
    unsigned char mode;
    char pad3[0xe];
    State *state;
    char pad4[0xc];
    unsigned int flags;
} Object;

extern void func_01AB40(Position *position);
extern int func_0833A0(char *object, int compare);
extern void func_1698B8(Object *object, int old_mode, int new_mode);
extern float func_083378(void *object);
extern int func_014EC0(char *object, float height, float limit2, float threshold);

void func_16A3D0(Object *object)
{
    State *state = object->state;
    Object *target = state->target;
    int transition;
    float phase;

    func_01AB40(&target->position);
    transition = func_0833A0((char *)object, 0);
    if (transition) {
        if (state->target->flags & 8)
            func_1698B8(object, object->mode, 11);
        else
            func_1698B8(object, object->mode, 12);
        state->flags &= 0xfe;
        return;
    }
    if ((state->flags & 1) || (state->target->flags & 8))
        return;
    phase = func_083378(object);
    if (0.5333333611488342f <= phase && phase <= 0.6333333253860474f) {
        if (func_014EC0((char *)object, 1.2f, 2.25f, 0.8f)) {
            Vector delta;

            target = state->target;
            delta.x = target->position.x - object->position.x;
            delta.y = target->position.y - object->position.y;
            delta.z = target->position.z - object->position.z;
            target = state->target;
            target->class_data->hit(target, 2, 1, &object->position.x, (char *)&delta, object, 1.0f);
            state->flags |= 1;
        }
    }
}
