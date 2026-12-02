/* USA LEVEL_01.REL:1B99A0. Retained C reconstruction.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * 640 of 640 bytes, 134 differing words. First byte at +0x4.
 * Reopen when the descriptor initializer and dispatcher connect this update
 * slot to the context and the effect arguments.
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
    unsigned char reserved00[0x2C];
    Attachment *attachment;
    unsigned char reserved30[0xC];
    void *controller;
} Properties;

typedef struct {
    ColliderHandle collider;
    unsigned char reserved04[0x40];
    float effect[7];
    unsigned char slot;
    unsigned char reserved61[0xF];
    float lifetime;
    float transition_time;
} State;

struct Object {
    unsigned char reserved00[0x45];
    unsigned char phase;
    unsigned char reserved46[0xE];
    Properties *properties;
    State *state;
};

extern float D_00228A00[];
extern float D_00228A10[];
extern void func_17B608(Object *);
extern void func_1BADE0(Object *, unsigned int);
extern void func_1CDBC8(float, float, float *, Object *, const float *, const float *, Object *);

int func_1B99A0(Object *object, int event, unsigned int mode, const float *from,
                 const float *direction, Object *other, float elapsed)
{
    Properties *props = object->properties;
    State *state = object->state;

    if ((unsigned int)(object->phase - 0x16) < 2 && event != 7)
        return 1;
    if (event == 10)
        goto remove;

    if (event == 6 && 0.0f < state->lifetime)
        func_0170C0(object, 1, props->attachment, state->slot);
    else if (event == 7)
        func_0170C0(object, 0, props->attachment, state->slot);
    if (props->controller != 0)
        return 1;

    state->lifetime -= elapsed;
    if (!(state->lifetime <= 0.0f)) {
        if (1.5f <= state->transition_time && object->phase != 0x1A && mode != 0) {
            func_1BADE0(object, 0x1A);
            state->transition_time = 0.0f;
        }
        return 2;
    }
    func_0170C0(object, 0, props->attachment, state->slot);
    if (event == 11)
        goto remove;
    func_0170C0(object, 0, props->attachment, state->slot);
    if (props->attachment != 0)
        props->attachment->slots[state->slot].flags &= 0xFB;
    if ((unsigned int)(object->phase - 0xB) < 2) {
        func_17B608(object);
        goto remove;
    }
    func_1CDBC8(D_00228A00[mode], D_00228A10[mode], state->effect,
                object, from, direction, other);
    release_collider(&state->collider);
    func_1BADE0(object, 0x16);
    return 3;

remove:
    func_07C670(object, 1);
    return 3;
}
