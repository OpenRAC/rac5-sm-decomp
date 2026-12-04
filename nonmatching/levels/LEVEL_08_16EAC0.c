/* USA LEVEL_08:0x16EAC0, 552-byte body.
 * pinned, gnu-ee-trial, -O2 -G0. 552 bytes, 20 differing words,
 * first difference +0x8.
 * Reopen: Reconcile the forwarded callback contracts and recover scheduling
 * of the entry GPR/FPR saves and mixed-bank call arguments.
 */
typedef struct Object Object;
typedef struct {
    void *parent;
} Info;

typedef struct {
    unsigned char padding00[0x2C];
    Object *linked;
    unsigned char padding30[0x0C];
    float probe[3];
    unsigned char timer[0x54];
    unsigned char effect[0x28];
    float effectScale;
} State;

struct Object {
    unsigned char padding00[0x45];
    unsigned char stage;
    unsigned char padding46[2];
    void *model;
    unsigned char padding4C[8];
    Info *info;
    State *state;
    unsigned char padding5C[8];
    int flags;
    unsigned char padding68[8];
    float value;
};

typedef struct {
    unsigned char padding00[0x96C];
    float timer;
    float timerLimit;
} World;

extern World D_002843D0;
extern char D_00279F78[];
extern int func_1CADD8(Object *object, float *probe, const void *context);
extern void func_1CAD10(Object *object, Object *linked, float *probe);
extern int func_20EC50(void *timer, Object *object, int event, int mode,
                       const float *origin, const float *vector, Object *other, float amount);
extern void func_1F9DB0(void *parent, Object *object);
extern void func_0845F8(Object *object, int notify);
extern void func_08A6F8(Object *object);
extern void func_1FC9A8(Object *object, int parent, float *record, unsigned int kind);
extern void func_220288(float *effectScale, Object *object, Object *other, int enabled);
extern void func_21FCB0(void *effect, Object *object, Object *other);
extern void func_1FB3A0(void);

int func_16EAC0(Object *object, int event, int mode, const float *origin,
                const float *vector, Object *other, float amount)
{
    Info *info = object->info;
    State *state = object->state;
    float remaining;

    if (event == 4) {
        if (func_1CADD8(object, state->probe, D_00279F78)) {
            object->stage = 1;
            return 2;
        }
        return 0;
    }

    if (object->value <= 0.0f || mode == 3) {
        if (object->stage != 0) {
            func_1CAD10(object, state->linked, state->probe);
            object->stage = 0;
        }
        if (func_20EC50(state->timer, object, event, mode, origin, vector, other, amount))
            return 0;

        remaining = D_002843D0.timer - amount;
        D_002843D0.timer = remaining;
        if (remaining <= 0.0f) {
            D_002843D0.timer = 0.0f;
            func_1F9DB0(info->parent, object);
            object->flags = (object->flags & ~0x10) | 0x20;
            func_0845F8(state->linked, 1);
            func_08A6F8(object);
            state->linked = 0;
            func_1FC9A8(object, (int)info->parent, (float *)state, 0xB00385E8u);
            *(int *)((char *)object->model + 0xDC) = 0;
        } else if (D_002843D0.timerLimit < remaining) {
            D_002843D0.timer = D_002843D0.timerLimit;
        }
        if (0.0f < amount)
            object->value = 15.0f;
    }

    if (0.0f < amount) {
        func_220288(&state->effectScale, object, other, 1);
        func_21FCB0(state->effect, object, other);
        func_1FB3A0();
    }
    return 2;
}
