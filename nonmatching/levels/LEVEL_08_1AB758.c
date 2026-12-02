/* USA LEVEL_08_1AB758, 2 December 2026.
 * pinned links 708/808 bytes with 191 differing words from +0x18.
 * Reopen with the original class-link inlining and aggregate-copy shape.
 */
typedef struct {
    float row[4][4];
} Transform;

typedef struct Object Object;
typedef void (*ObjectUpdate)(Object *);

typedef struct {
    Transform transform;
    void *class_info;
} LinkedObject;

typedef struct {
    char pad_00[0xDC];
    ObjectUpdate update;
} AnimationState;

typedef struct {
    Transform transform;
    float step[3];
    unsigned int sound_state;
} State;

struct Object {
    char pad_00[0x48];
    AnimationState *animation;
    char pad_4C[8];
    unsigned int *links;
    State *state;
    char pad_5C[8];
    unsigned int flags;
};

extern char *D_0024FC54;
extern float func_084B98(Object *object, unsigned int index);
extern void func_1AC008(Object *object);

static __inline__ int ResolveLink(unsigned int *slot)
{
    unsigned int offset = *slot;
    LinkedObject *linked;

    if (offset != 0) {
        linked = (LinkedObject *)(D_0024FC54 + offset);
        if (linked->class_info != 0) {
            *slot = (unsigned int)linked;
            return 1;
        }
        *slot = 0;
    }
    return 0;
}

int func_1AB758(Object *object)
{
    unsigned int *links = object->links;
    State *state;
    LinkedObject *end;
    unsigned int first;

    object->flags |= 0x20;
    first = links[0];
    if (first != 0) {
        links[0] = (unsigned int)(D_0024FC54 + first);
    }

    if (first != 0 &&
        ResolveLink(&links[1]) && ResolveLink(&links[2]) &&
        ResolveLink(&links[3]) && ResolveLink(&links[4]) &&
        ResolveLink(&links[5]) && ResolveLink(&links[6]) &&
        ResolveLink(&links[7])) {
        state = object->state;
        state->transform = ((LinkedObject *)links[4])->transform;
        end = (LinkedObject *)links[5];
        state->step[0] = end->transform.row[3][0] - state->transform.row[3][0];
        state->step[1] = end->transform.row[3][1] - state->transform.row[3][1];
        state->step[2] = end->transform.row[3][2] - state->transform.row[3][2];
        state->step[0] *= 1.0f / 60.0f;
        state->step[1] *= 1.0f / 60.0f;
        state->step[2] *= 1.0f / 60.0f;
        func_084B98(object, 7);
        state->sound_state = 0;
        object->animation->update = func_1AC008;
        return 1;
    }
    return 0;
}
