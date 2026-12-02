/* USA LEVEL_05.REL 0x185178, 392 bytes.
 * Measured with pinned/gnu-ee-trial (-O2 -G0).
 * 368/392 bytes, 67 differing words, first word +0x70.
 * Recover the link-resolution branch layout and verify the zero-offset paths against the registered class instances.
 */
typedef struct Obj Obj;

typedef union {
    unsigned int offset;
    Obj *obj;
} ObjRef;

typedef struct {
    ObjRef focus;
    ObjRef first;
    ObjRef second;
} Config;

typedef struct {
    char pad00[0x3C];
    unsigned int timer;
    char pad40[8];
    unsigned char mode;
    unsigned char unlocked;
    char pad4A[2];
} State;

typedef struct {
    char pad00[0xDC];
    void (*update)(Obj *);
} Hooks;

struct Obj {
    char pad00[0x40];
    void *model;
    char pad44[4];
    Hooks *hooks;
    char pad4C[8];
    Config *config;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

extern char *D_1F5E14;
extern unsigned int func_0261F0(int index, unsigned int bit);
extern unsigned char func_0263C0(unsigned int index);
extern void func_1871A8(Obj *obj);
extern void *memset(void *ptr, int value, unsigned int size);

static __inline__ int resolve_link(ObjRef *ref)
{
    Obj *obj;

    if (!ref->offset)
        return 1;

    obj = (Obj *)(D_1F5E14 + ref->offset);
    if (obj->model) {
        ref->obj = obj;
        return 1;
    }

    ref->obj = 0;
    return 0;
}

int func_185178(Obj *obj)
{
    State *state = obj->state;
    Config *config = obj->config;
    unsigned int focus;

    memset(state, 0, sizeof(*state));
    if (func_0261F0(0x72, 0) && func_0263C0(6) == 0) {
        state->unlocked = 1;
    } else {
        state->unlocked = 0;
        if (func_0261F0(0x72, 0) == 1)
            return -1;
    }

    focus = config->focus.offset;
    config->focus.obj = (Obj *)(D_1F5E14 + focus);
    if (!focus || !resolve_link(&config->first) || !resolve_link(&config->second))
        return 0;
    obj->hooks->update = func_1871A8;
    obj->flags |= 0x20;
    config->second.obj->flags |= 0x20;
    config->second.obj->flags |= 0x10;
    state->mode = 0;
    state->timer = 0;
    return 1;
}
