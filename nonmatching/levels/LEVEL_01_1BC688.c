/* USA LEVEL_01.REL:1BC688. Retained C reconstruction.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * 732 of 748 bytes, 185 differing words. First byte at +0x4.
 * Reopen when the descriptor initializer and dispatcher connect this update
 * slot to the event, scalar mode and optional operands.
 */

typedef struct Object Object;

typedef struct {
    unsigned char reserved00[0x18];
    unsigned char flags;
    unsigned char reserved19[3];
} AttachmentSlot;

typedef struct {
    unsigned char reserved00[0x58];
    AttachmentSlot *slots;
} Attachment;

typedef struct {
    unsigned short handle;
    unsigned char reserved02;
    unsigned char pool;
} ColliderHandle;

typedef struct {
    unsigned char reserved00[0x68];
} ColliderPool;

extern ColliderPool D_0022F6F8[];
extern void func_095858(ColliderPool *, unsigned int);
extern void func_0170C0(Object *, int, Attachment *, unsigned char);
extern void func_07C670(Object *, int);

static __inline__ void release_collider(ColliderHandle *handle)
{
    if (handle->handle != 0xFFFF) {
        func_095858(&D_0022F6F8[handle->pool], handle->handle);
        handle->handle = 0xFFFF;
    }
}

typedef struct {
    Attachment *attachment;
    unsigned char reserved04[0x2C];
    void *controller;
    unsigned char reserved34[8];
    unsigned int attachment_state;
    unsigned char reserved40[0xC];
    void *target;
} Properties;

typedef struct {
    ColliderHandle collider;
    unsigned char reserved04[0x30];
    float effect[14];
    float lifetime;
    unsigned char reserved70[4];
    int transition_time;
    unsigned char slot;
    unsigned char reserved79[2];
    unsigned char next_phase;
} State;

struct Object {
    unsigned char reserved00[0x45];
    unsigned char phase;
    unsigned char reserved46[0xE];
    Properties *properties;
    State *state;
};

extern void func_0146C0(float *, Object *, const float *, const float *, Object *);
extern void func_07CD28(Object *, unsigned int, float, int, int, float);
extern void func_1BDD40(Object *, unsigned int);
extern int rand(void);

int func_1BC688(Object *object, int event, unsigned int mode, const float *from,
                 const float *direction, Object *other, float elapsed)
{
    Properties *props = object->properties;
    State *state = object->state;
    unsigned char phase;
    float zero;

    if (props->controller != 0 || props->target != 0)
        return 1;
    phase = object->phase;
    if ((phase == 0x16 || phase == 7) && event != 7)
        return 1;
    if (event == 6 && 0.0f < state->lifetime)
        func_0170C0(object, 1, props->attachment, state->slot);
    else if (event == 7)
        func_0170C0(object, 0, props->attachment, state->slot);
    else if (event == 10)
        goto remove;

    props->attachment->slots[state->slot].flags &= 0xFB;
    props->attachment_state = 0;
    state->lifetime -= elapsed;
    func_0146C0(state->effect, object, from, direction, other);
    state->effect[3] = 0.0f;
    zero = state->effect[3];
    if (state->lifetime <= zero) {
        func_0170C0(object, 0, props->attachment, state->slot);
        if (event == 11)
            goto remove;
        release_collider(&object->state->collider);
        func_1BDD40(object, 0x16);
        return 3;
    }

    if (state->transition_time == 0) {
        state->transition_time = 0xF;
        phase = object->phase;
        if (phase == 0x15) {
            if (mode != 0)
                func_07CD28(object, 0xC, 0.125f, 0, 1, zero);
        } else {
            if ((unsigned char)(phase - 0xF) < 2 || phase == 0x14) {
                if ((float)rand() * 0x1p-31f * 3.0f + zero == zero)
                    state->next_phase = 0x11;
                else
                    state->next_phase = 0xF;
            } else if (phase == 7) {
                state->next_phase = 0xD;
            } else {
                state->next_phase = phase;
            }
            if (mode != 0)
                func_1BDD40(object, 0x15);
        }
    }
    return 2;

remove:
    func_07C670(object, 1);
    return 3;
}
